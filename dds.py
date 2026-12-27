#!/usr/bin/env python3
"""One tool for the whole project.

  python dds.py setup            find your game, install the compiler, check it all works
  python dds.py next             suggest functions nobody has solved yet
  python dds.py show ADDR        read a function (add --callers to see who uses it)
  python dds.py new ADDR         create the source file to edit
  python dds.py check ADDR       compile it and compare it with the game
  python dds.py verify           re-check every solved function
  python dds.py verify --ci      the same without the game (checks code bytes only)
"""
import argparse
import csv
import hashlib
import json
import random
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
LOCAL = ROOT / ".local"
SRC = ROOT / "src"
CSV = ROOT / "functions.csv"
EXE_SHA = "304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17"
EXE_REL = Path("steamapps/common/DrugDealerSimulator/DrugDealerSimulator/Binaries/Win64/"
               "DrugDealerSimulator-Win64-Shipping.exe")
FLAGS = ["/nologo", "/c", "/O2", "/GS-", "/Gy", "/GR-", "/W3", "/std:c++14", "/Zc:inline-"]
BASE = 0x140000000

# Things that force the compiler's hand or copy the answer instead of explaining it.
BANNED = [
    (r"\b_{1,2}asm\b", "assembly is not C++"),
    (r"\b_{1,2}emit\b|\.byte\b", "raw bytes are not C++"),
    (r"#\s*pragma\s+(?!once\b|pack\b)|__pragma", "pragmas that steer the compiler"),
    (r"\b__declspec\s*\(\s*(allocate|code_seg|naked)\b", "placing bytes by hand"),
    (r"\b_(Read|Write|ReadWrite)Barrier\b", "barriers used to steer the compiler"),
    (r"\b(undefined[1248]|[ui]Var\d+|p[a-z]?Var\d+|param_\d+|local_[0-9a-f]*\d[0-9a-f]*|FUN_[0-9a-f]+)\b",
     "decompiler leftovers; give it a real name"),
    (r"#\s*include\s*[<\"](?!intrin\.h>|[\w/]+\.h\")",
     "only headers from src/include, or <intrin.h>"),
]


def die(msg):
    raise SystemExit(f"error: {msg}")


# ---------------------------------------------------------------- game file

class Game:
    def __init__(self, path):
        self.d = Path(path).read_bytes()
        d = self.d
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        count, opt = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
        self.secs = [struct.unpack_from("<IIII", d, pe + 24 + opt + 40 * i + 8) for i in range(count)]
        self.pdata = struct.unpack_from("<II", d, pe + 24 + 112 + 24)

    def read(self, va, size):
        rva = va - BASE
        for vsize, start, raw, off in self.secs:
            if start <= rva < start + raw and rva + size <= start + raw:
                return self.d[off + rva - start:off + rva - start + size]
        return None


def config():
    f = LOCAL / "config.json"
    return json.loads(f.read_text("utf-8")) if f.exists() else {}


def steam_exes():
    try:
        import winreg
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam") as k:
            steam = Path(winreg.QueryValueEx(k, "SteamPath")[0])
    except (ImportError, OSError):
        return
    libs = [steam]
    vdf = steam / "steamapps/libraryfolders.vdf"
    if vdf.exists():
        libs += [Path(p.replace("\\\\", "\\"))
                 for p in re.findall(r'"path"\s+"([^"]+)"', vdf.read_text("utf-8", "replace"))]
    for lib in libs:
        if (lib / EXE_REL).exists():
            yield lib / EXE_REL


def load_game():
    path = config().get("exe")
    if not path or not Path(path).exists():
        die("game not set up on this PC. Run: python dds.py setup")
    game = Game(path)
    if hashlib.sha256(game.d).hexdigest() != EXE_SHA:
        die("your game file is a different version from the one this project uses")
    return game


def functions():
    if not CSV.exists():
        die("functions.csv is missing")
    with open(CSV, encoding="utf-8", newline="") as fh:
        return {int(r["address"], 16): r for r in csv.DictReader(fh)}


# ---------------------------------------------------------------- reading code

def disasm(code, va):
    try:
        from capstone import CS_ARCH_X86, CS_MODE_64, Cs
    except ImportError:
        die("missing package. Run: python -m pip install -r requirements.txt")
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    md.detail = True
    return list(md.disasm(code, va))


def address_fields(code, va):
    """{offset of a 4-byte address field: address it points at}, for targets outside the function."""
    out = {}
    for ins in disasm(code, va):
        pos = ins.address - va
        if ins.disp_size == 4 and "[rip" in ins.op_str:
            out[pos + ins.disp_offset] = ins.address + ins.size + ins.disp
        elif ins.imm_size == 4 and (ins.mnemonic == "call" or ins.mnemonic.startswith("j")):
            target = ins.operands[0].imm
            if not va <= target < va + len(code):
                out[pos + ins.imm_offset] = target
    return out


def masked_hash(code, fields):
    b = bytearray(code)
    for off in fields:
        b[off:off + 4] = b"\0\0\0\0"
    return hashlib.sha256(b).hexdigest()


def describe(game, funcs, va):
    if va in funcs:
        return funcs[va]["name"] or f"sub_{va:x}"
    raw = game.read(va, 160)
    if raw:
        for text in (raw.split(b"\0\0")[0].replace(b"\0", b""), raw.split(b"\0")[0]):
            if len(text) >= 4 and re.fullmatch(rb"[\x20-\x7e]+", text):
                return json.dumps(text.decode("ascii"))
    return ""


def constant(game, ins, target):
    """The value of a float constant an instruction reads from the game's read-only data, or ''."""
    start, raw = game.secs[1][1], game.secs[1][2]
    if not start <= target - BASE < start + raw or "xmm" not in ins.op_str:
        return ""
    if ins.mnemonic.endswith("ss"):
        return f"= {struct.unpack('<f', game.read(target, 4))[0]:.9g}f"
    if ins.mnemonic.endswith("sd"):
        return f"= {struct.unpack('<d', game.read(target, 8))[0]:.17g}"
    if ins.mnemonic.endswith(("ps", "pd")):
        return "= mask " + game.read(target, 16).hex()
    return ""


def show_lines(game, funcs, code, va, fields=None):
    fields = address_fields(code, va) if fields is None else fields
    lines = []
    for ins in disasm(code, va):
        note = ""
        for off, target in fields.items():
            if ins.address - va <= off < ins.address - va + ins.size:
                note = f"   ; 0x{target:x} {constant(game, ins, target) or describe(game, funcs, target)}"
        lines.append(f"  +{ins.address - va:03x}  {ins.mnemonic:8}{ins.op_str}{note}")
    return lines


# ---------------------------------------------------------------- compiled objects

class Obj:
    def __init__(self, path):
        d = self.d = Path(path).read_bytes()
        nsec, _, symoff, nsym = struct.unpack_from("<HIII", d, 2)
        strings = symoff + 18 * nsym
        self.secs = []
        for i in range(nsec):
            o = 20 + 40 * i
            size, raw, rel, _, nrel = struct.unpack_from("<IIIIH", d, o + 16)
            if struct.unpack_from("<I", d, o + 36)[0] & 0x01000000:
                die("object has too many relocations")
            self.secs.append((struct.unpack_from("<I", d, o + 36)[0], size, raw,
                              [struct.unpack_from("<IIH", d, rel + 10 * j) for j in range(nrel)]))
        self.syms, i = {}, 0
        while i < nsym:
            o = symoff + 18 * i
            if d[o:o + 4] == b"\0\0\0\0":
                p = strings + struct.unpack_from("<I", d, o + 4)[0]
                name = d[p:d.index(b"\0", p)].decode()
            else:
                name = d[o:o + 8].rstrip(b"\0").decode()
            value, sec, typ, cls, aux = struct.unpack_from("<IhHBB", d, o + 8)
            self.syms[i] = (name, value, sec, typ, cls)
            i += 1 + aux

    def data(self, sec):
        _, size, raw, _ = self.secs[sec - 1]
        return self.d[raw:raw + size] if raw else bytes(size)


def plain(sym):
    """'?Tick@Shop@@QEAAXXZ' -> 'Shop::Tick'; operators and constructors stay as they are."""
    m = re.match(r"\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@", sym)
    if not m:
        return sym
    return "::".join(m[2].split("@")[:-1][::-1] + [m[1]])


# ---------------------------------------------------------------- source files

def header(text):
    m = re.search(r"^// address:\s*(0x[0-9a-fA-F]+)\s*$", text, re.M)
    n = re.search(r"^// name:\s*(\S+)\s*$", text, re.M)
    if not m or not n:
        die("the file must start with '// address: 0x...' and '// name: ...'")
    uses = {}
    for name, addr in re.findall(r"^// uses:\s*(\S+)\s*=\s*(0x[0-9a-fA-F]+)\s*$", text, re.M):
        uses[name] = int(addr, 16)
    return int(m[1], 16), n[1], uses


def lint(text):
    no_comments = re.sub(r"//[^\n]*|/\*.*?\*/", " ", text, flags=re.S)
    bad = [f"{why}: '{m[0].strip()}'" for pat, why in BANNED for m in [re.search(pat, no_comments)] if m]
    for m in re.finditer(r"\b(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{", no_comments):
        if (SRC / "include" / "types" / f"{m[1]}.h").exists():
            bad.append(f"{m[1]} already exists: use #include \"types/{m[1]}.h\"")
    if re.search(r"\b[A-Za-z]:[\\/]|[\w.]+@[\w.]+\.\w", text):
        bad.append("remove local paths and e-mail addresses")
    return bad


def lint_headers():
    out = []
    for f in sorted((SRC / "include").rglob("*")):
        if f.is_dir():
            continue
        text = re.sub(r"//[^\n]*|/\*.*?\*/", " ", f.read_text("utf-8"), flags=re.S)
        bad = [why for pat, why in BANNED if re.search(pat, text)]
        if f.name != "core.h" and re.search(r"#\s*(define|undef)\b", text):
            bad.append("macros in shared headers")
        if f.suffix != ".h":
            bad.append("only .h files belong here")
        out += [f"{f.relative_to(SRC).as_posix()}: REFUSED {b}" for b in bad]
    return out


def compile_file(src, obj):
    sys.path.insert(0, str(ROOT / "tools"))
    import get_compiler
    cl = get_compiler.find_cl()
    if not cl:
        die("compiler not installed. Run: python dds.py setup")
    inc = cl.parents[3] / "include"
    r = subprocess.run([str(cl), *FLAGS, "/X", f"/I{SRC / 'include'}", f"/I{inc}",
                        f"/Fo{obj}", str(src)], capture_output=True, text=True, errors="replace", timeout=120)
    return r.returncode == 0, (r.stdout + r.stderr).strip()


class Result:
    def __init__(self, status, detail="", lines=(), uses=None):
        self.status, self.detail, self.lines, self.uses = status, detail, list(lines), uses or {}

    @property
    def ok(self):
        return self.status == "MATCH"


def check_file(src, funcs, game=None):
    """MATCH only if every byte equals the game's, and every address points at the declared thing."""
    text = src.read_text("utf-8")
    try:
        va, name, uses = header(text)
    except SystemExit as e:
        return Result("BAD FILE", str(e))
    if va not in funcs:
        return Result("BAD FILE", f"0x{va:x} is not in functions.csv")
    if src.stem.lower() != f"{va:x}":
        return Result("BAD FILE", f"the file must be called {va:x}.cpp")
    bad = lint(text)
    if bad:
        return Result("REFUSED", "; ".join(bad))
    row = funcs[va]
    size = int(row["size"])
    with tempfile.TemporaryDirectory() as tmp:
        ok, out = compile_file(src, Path(tmp) / "a.obj")
        if not ok:
            return Result("DOES NOT COMPILE", out)
        obj = Obj(Path(tmp) / "a.obj")

    hits = [s for s in obj.syms.values()
            if s[2] > 0 and s[3] == 0x20 and name in (s[0], plain(s[0]))]
    if len(hits) != 1:
        have = sorted({plain(s[0]) for s in obj.syms.values() if s[2] > 0 and s[3] == 0x20})
        return Result("BAD FILE", f"'// name: {name}' must name exactly one function; the file has {have}")
    _, start, sec, _, _ = hits[0]
    cand = bytearray(obj.data(sec)[start:])
    relocs = [(off - start, sym, typ) for off, sym, typ in obj.secs[sec - 1][3] if off >= start]
    if any(typ not in range(4, 10) for _, _, typ in relocs):
        return Result("NOT SUPPORTED", "this function uses a jump table or similar; the checker can't compare it yet")
    # A function calling itself: fill in the real distance, so it can only match the same call in the game.
    for off, sym, typ in relocs:
        if obj.syms[sym][2] == sec and off + 4 <= len(cand):
            addend = struct.unpack_from("<i", cand, off)[0]
            struct.pack_into("<i", cand, off, obj.syms[sym][1] - start + addend - (off + typ))
    relocs = [r for r in relocs if obj.syms[r[1]][2] != sec]
    problems = undeclared(obj, relocs, uses) + wrong_names(funcs, va, name, uses)
    for _, sym, _ in relocs:
        s = obj.syms[sym]
        if s[2] > 0 and obj.secs[s[2] - 1][0] & 0x80000000:
            problems.append(f"{plain(s[0])}: declare globals 'extern' with a '// uses:' line, don't define them here")

    if game is None:
        if len(cand) == size and masked_hash(cand, [o for o, _, _ in relocs]) == row["sha256"]:
            return Result("WRONG TARGET", "; ".join(problems)) if problems else Result("MATCH", uses=uses)
        return Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}")

    want = game.read(va, size)
    want_fields = address_fields(want, va)
    for off, sym, typ in relocs:
        if off not in want_fields or off + 4 > len(cand):
            continue
        addend = struct.unpack_from("<i", cand, off)[0]
        target = want_fields[off]
        bias = typ  # REL32 counts from the end of the field, REL32_1 one byte later, and so on
        thing = target if addend == 0 else target - addend
        s = obj.syms[sym]
        if s[2] > 0:
            blob = obj.data(s[2])[s[1]:]
            if obj.secs[s[2] - 1][3]:
                problems.append(f"{s[0]}: data containing addresses can't be checked yet; declare it extern")
            elif game.read(thing, len(blob)) != blob:
                problems.append(f"constant or text at +{off:x} differs from the game's at 0x{thing:x}")
        else:
            key = next((k for k in (s[0], plain(s[0])) if k in uses), None)
            if key and uses[key] != thing:
                problems.append(f"{key} is declared as 0x{uses[key]:x} but the game uses 0x{thing:x} "
                                f"{describe(game, funcs, thing)}")
        struct.pack_into("<i", cand, off, target - (va + off + bias))
    if bytes(cand) == want:
        return Result("WRONG TARGET", "; ".join(problems)) if problems else Result("MATCH", uses=uses)

    a = show_lines(game, funcs, want, va, want_fields)
    b = show_lines(game, funcs, bytes(cand), va, {o: want_fields[o] for o, _, _ in relocs if o in want_fields})
    import difflib
    strip = [re.sub(r"^  \+\w+", "", x) for x in a], [re.sub(r"^  \+\w+", "", x) for x in b]
    lines = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, *strip, autojunk=False).get_opcodes():
        if tag == "equal":
            lines += ["      " + x for x in a[i1:i2]]
        else:
            lines += ["GAME  " + x for x in a[i1:i2]] + ["YOURS " + x for x in b[j1:j2]]
    same = sum(x == y for x, y in zip(cand, want))
    return Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}; {same} bytes in the right place"
                  + ("".join("\n  " + p for p in problems)), lines)


def undeclared(obj, relocs, uses):
    out = []
    for _, sym, _ in relocs:
        name, _, sec, _, _ = obj.syms[sym]
        if sec == 0 and name == "__isa_available":
            out.append("the compiler turned your loop into vector code; the game's loop has another shape "
                       "(try a pointer loop)")
        elif sec == 0 and name not in uses and plain(name) not in uses:
            out.append(f"add '// uses: {plain(name)} = 0x...' with its address in the game")
    return sorted(set(out))


def wrong_names(funcs, va, name, uses):
    """Names we already know from the game must be used as they are."""
    out = []
    for label, addr in [(name, va), *uses.items()]:
        known = funcs.get(addr, {}).get("name")
        if known and label != known:
            out.append(f"0x{addr:x} is called {known}, not {label}")
    return out


def solved_files():
    return sorted(p for p in SRC.glob("*/*.cpp"))


def find_source(addr):
    return next((p for p in solved_files() if p.stem.lower() == f"{addr:x}"), None)


# ---------------------------------------------------------------- commands

def cmd_setup(a):
    if sys.version_info < (3, 9):
        die("Python 3.9 or newer is needed")
    subprocess.run([sys.executable, "-m", "pip", "install", "-q", "-r", str(ROOT / "requirements.txt")], check=True)
    choices = [Path(a.exe)] if a.exe else list(steam_exes())
    exe = next((p for p in choices if p.exists()
                and hashlib.sha256(p.read_bytes()).hexdigest() == EXE_SHA), None)
    if not exe:
        die("could not find the right version of the game. Install Drug Dealer Simulator (the first one) "
            "in Steam, or run: python dds.py setup --exe \"path to DrugDealerSimulator-Win64-Shipping.exe\"")
    LOCAL.mkdir(exist_ok=True)
    (LOCAL / "config.json").write_text(json.dumps({"exe": str(exe)}), "utf-8")
    print("game      ok (only read, never changed)")
    sys.path.insert(0, str(ROOT / "tools"))
    import get_compiler
    get_compiler.install()
    print("compiler  ok (MSVC 14.38)")
    done = solved_files()
    if done:
        r = check_file(done[0], functions(), load_game())
        if not r.ok:
            die(f"test function {done[0].name} did not match: {r.status} {r.detail}")
        print("checker   ok")
    print("\nReady. Next: python dds.py next")


def cmd_next(a):
    done = {int(p.stem, 16) for p in solved_files()}
    game = {va: r for va, r in functions().items() if r["kind"] == "game"}
    todo = [r for va, r in game.items() if va not in done]
    todo.sort(key=lambda r: int(r["size"]))
    todo = [r for r in todo if a.min <= int(r["size"]) <= a.max]
    # A random pick from the easy end, so two people rarely start on the same one.
    pick = sorted(random.sample(todo[:max(60, a.count)], min(a.count, len(todo))), key=lambda r: int(r["size"]))
    for r in pick:
        print(f"{r['address']}  {r['size']:>5} bytes  {r['name'] or '(no name known)'}")
    print(f"\n{len(done & set(game))} solved, {len(game) - len(done & set(game))} left. Read one with: python dds.py show ADDR")


def outside(game, va):
    """A function that is not on our list, such as engine code, from the exe's own table of functions."""
    rva, size = game.pdata
    for start, end, _ in struct.iter_unpack("<III", game.read(BASE + rva, size - size % 12)):
        if BASE + start == va:
            return {"size": end - start, "name": "(not on our list; its start only, if it is a long function)"}
    return None


def cmd_show(a):
    funcs, game = functions(), load_game()
    r = funcs.get(a.addr) or outside(game, a.addr)
    if not r:
        die("no function known at that address")
    print(f"0x{a.addr:x}  {r['size']} bytes  {r['name'] or '(no name known)'}")
    print("\n".join(show_lines(game, funcs, game.read(a.addr, int(r["size"])), a.addr)))
    if a.callers:
        print("used by:")
        for va, f in funcs.items():
            if a.addr in address_fields(game.read(va, int(f["size"])), va).values():
                print(f"  0x{va:x} {f['name']}")


def cmd_new(a):
    funcs, game = functions(), load_game()
    if a.addr not in funcs:
        die("that address is not in functions.csv")
    if find_source(a.addr):
        die(f"already exists: {find_source(a.addr).relative_to(ROOT)}")
    r = funcs[a.addr]
    path = SRC / "game" / f"{a.addr:x}.cpp"
    path.parent.mkdir(parents=True, exist_ok=True)
    code = game.read(a.addr, int(r["size"]))
    fields = address_fields(code, a.addr)
    constants = {t for ins in disasm(code, a.addr) for off, t in fields.items()
                 if ins.address - a.addr <= off < ins.address - a.addr + ins.size and constant(game, ins, t)}
    targets = sorted(set(fields.values()) - constants)
    notes = "".join(f"// target 0x{t:x} {describe(game, funcs, t)}\n" for t in targets)
    name = r["name"] or "RenameMe"
    cls = name.rpartition("::")[0]
    include = f"types/{cls}.h" if (SRC / "include" / "types" / f"{cls}.h").exists() else "core.h"
    path.write_text(f"// address: 0x{a.addr:x}\n// name: {name}\n"
                    + (f"//\n// Things this function touches. Turn each one you declare yourself into a line like\n"
                       f"//   uses: TheName = 0x...\n// and delete the rest.\n{notes}" if notes else "")
                    + f"#include \"{include}\"\n\nvoid {name}()\n{{\n}}\n", "utf-8", newline="\n")
    if cls:
        print(f"declare the method in src/include/methods/{cls}.h")
    print(f"created {path.relative_to(ROOT)}")


def cmd_check(a):
    src = find_source(a.addr) or die("no source file yet. Run: python dds.py new ADDR")
    r = check_file(src, functions(), load_game())
    print(r.status + (f": {r.detail}" if r.detail else ""))
    if r.lines:
        print("\n".join(r.lines))
    return 0 if r.ok else 1


def cmd_verify(a):
    funcs = functions()
    game = None if a.ci else load_game()
    files = solved_files()
    with ThreadPoolExecutor(4) as ex:
        results = list(ex.map(lambda p: check_file(p, funcs, game), files))
    bad = [(p, r) for p, r in zip(files, results) if not r.ok]
    for p, r in bad:
        print(f"{p.relative_to(SRC).as_posix()}: {r.status} {r.detail}")
    for line in lint_headers():
        bad.append(None)
        print(line)
    names = {}
    for p, r in zip(files, results):
        own = {header(p.read_text("utf-8"))[1]: int(p.stem, 16)} if r.ok else {}
        for name, addr in {**r.uses, **own}.items():
            if names.setdefault(name, addr) != addr:
                bad.append((p, r))
                print(f"{p.name}: {name} is 0x{addr:x} here but 0x{names[name]:x} elsewhere")
    good = [int(p.stem, 16) for p, r in zip(files, results) if r.ok]
    if len(set(good)) != len(good):
        bad.append(None)
        print("two files solve the same function")
    listed = {va: r for va, r in funcs.items() if r["kind"] == "game"}
    good = [v for v in good if v in listed]
    size = sum(int(funcs[v]["size"]) for v in good)
    total = sum(int(r["size"]) for r in listed.values())
    print(f"{len(good)} of {len(listed)} game functions match ({size / total:.2%} of the listed code); {len(bad)} problems")
    return 1 if bad else 0


def main():
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8", errors="replace")
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    addr = {"type": lambda s: int(s, 16)}
    s = sub.add_parser("setup"); s.add_argument("--exe"); s.set_defaults(fn=cmd_setup)
    s = sub.add_parser("next"); s.set_defaults(fn=cmd_next)
    s.add_argument("--count", type=int, default=8)
    s.add_argument("--min", type=int, default=0); s.add_argument("--max", type=int, default=1 << 30)
    s = sub.add_parser("show"); s.add_argument("addr", **addr)
    s.add_argument("--callers", action="store_true"); s.set_defaults(fn=cmd_show)
    s = sub.add_parser("new"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_new)
    s = sub.add_parser("check"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_check)
    s = sub.add_parser("verify"); s.add_argument("--ci", action="store_true"); s.set_defaults(fn=cmd_verify)
    a = p.parse_args()
    return a.fn(a) or 0


if __name__ == "__main__":
    sys.exit(main())
