#!/usr/bin/env python3
"""One tool for the whole project.

  python dds.py setup            find your game, install the compiler, check it all works
  python dds.py next             suggest functions nobody has solved yet
  python dds.py show ADDR        read a function (add --callers to see who uses it)
  python dds.py new ADDR         create the source file to edit
  python dds.py check ADDR       compile it and compare it with the game
  python dds.py save ADDR        keep an unfinished file in attempts/ for the next solver
  python dds.py equiv ADDR       show the equivalent record and hashes for a saved draft
  python dds.py status           matched files and equivalent records, counted separately
  python dds.py class NAME       list the functions of a class
  python dds.py field OFFSET     which classes have a known field there
  python dds.py quality [ADDR]   list names, casts and likely tricks (advice only)
  python dds.py verify           re-check every solved function, and that they fit together
  python dds.py verify --ci      the same without the game (checks code bytes only)
"""
import argparse
import contextlib
import csv
import difflib
import hashlib
import json
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
LOCAL = ROOT / ".local"
SRC = ROOT / "src"
CSV = ROOT / "functions.csv"
EXE_SHA = "304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17"
EXE_REL = Path("steamapps/common/DrugDealerSimulator/DrugDealerSimulator/Binaries/Win64/"
               "DrugDealerSimulator-Win64-Shipping.exe")
FLAGS = ["/nologo", "/c", "/O2", "/fp:fast", "/GS", "/Gy", "/GR-", "/W3", "/std:c++14", "/Zc:inline-", "/utf-8"]
BASE = 0x140000000
# What the compiler refers to by itself: for a switch, and to guard a function with an array on the stack (/GS).
RUNTIME = {"__ImageBase": BASE, "__security_cookie": 0x142d9ea00, "__security_check_cookie": 0x141e39ad0}
# The only data a solved file may bring along is what the compiler makes from a value written in the code.
CONSTANTS = ("??_C@", "__real@", "__xmm@", "__ymm@", "__zmm@", "__mask@")
CORE_DEFINE = "#define offsetof(type, field) __builtin_offsetof(type, field)"

# Things that force the compiler's hand or copy the answer instead of explaining it.
BANNED = [
    (r"\b_{1,2}asm\b", "assembly is not C++"),
    (r"\b_{1,2}emit\b|\.byte\b", "raw bytes are not C++"),
    (r"#\s*pragma\b(?!\s*(once|pack)\b)|__pragma|\b_Pragma\b", "pragmas that steer the compiler"),
    (r"\b(_CRT_\w+|_{2,3}MKID)\b", "compiler macros that can put a forbidden word together"),
    (r"\b_(Read|Write|ReadWrite)Barrier\b", "barriers used to steer the compiler"),
    (r"\b(undefined[1248]|[ui]Var\d+|p[a-z]?Var\d+|param_\d+|local_[0-9a-f]*\d[0-9a-f]*|FUN_[0-9a-f]+)\b",
     "decompiler leftovers; give it a real name"),
]


DECLSPECS = {"align", "dllimport", "noalias", "noinline", "noreturn", "nothrow", "novtable", "restrict"}
# Comments, strings and characters; numbers and names are matched too, so that 1'000 does not open a character.
TOKEN = re.compile(r"""(?P<comment>//[^\n]*|/\*.*?\*/)|(?P<text>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')"""
                   r"""|\.?\d(?:[eEpP][+-]|'?\w|\.)*|[^\W\d][\w$]*""", re.S)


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
        if "[rip" in ins.op_str:  # always 4 bytes, although capstone says disp_size 2 after a 66 prefix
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


def jump_table_entries(code, va):
    """{offset: target} for jump-table RVAs at the end of a function, or {} if not a clean jump table."""
    insns = disasm(code, va)
    if not insns:
        return {}
    end = max(ins.address + ins.size for ins in insns) - va
    if end == len(code):
        return {}
    entries = {}
    off = len(code) - 4
    while off >= 0:
        val = struct.unpack_from("<I", code, off)[0]
        target = BASE + val
        if va <= target < va + len(code):
            entries[off] = target
            off -= 4
        else:
            break
    if len(entries) < 2:
        return {}
    table_start = min(entries)
    if table_start > end:
        return {}
    gap = code[end:table_start]
    if gap and any(b != 0xCC for b in gap):
        return {}
    for o in range(table_start, len(code) - (len(code) - table_start) % 4, 4):
        if o not in entries:
            return {}
    return entries


def jump_table_hash(code, va, fields, jt_entries):
    b = bytearray(code)
    for off in fields:
        b[off:off + 4] = b"\0\0\0\0"
    for off, target in jt_entries.items():
        struct.pack_into("<i", b, off, target - va)
    return hashlib.sha256(b).hexdigest()


def describe(game, funcs, va, ours=None):
    if ours and va in ours:
        return f"{ours[va]} (our name, not the game's)"
    if va in funcs:
        return funcs[va]["name"] or f"sub_{va:x}"
    if va in RUNTIME.values():
        return next(n for n, x in RUNTIME.items() if x == va)
    raw = game.read(va, 4096) or game.read(va, 160)  # the shorter one near the end of a section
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


def constants(game, code, va, fields):
    """{offset of an address field: the value read there}, for reads of constants."""
    return {off: c for ins in disasm(code, va) for off, target in fields.items()
            if ins.address - va <= off < ins.address - va + ins.size for c in [constant(game, ins, target)] if c}


def show_lines(game, funcs, code, va, fields=None, ours=None):
    fields = address_fields(code, va) if fields is None else fields
    lines, table = [], jump_table_entries(code, va)
    for ins in disasm(code[:min(table)] if table else code, va):
        note = ""
        for off, target in fields.items():
            if ins.address - va <= off < ins.address - va + ins.size:
                note = f"   ; 0x{target:x} {constant(game, ins, target) or describe(game, funcs, target, ours)}"
        ops = ins.op_str
        if ins.mnemonic[0] == "j" and ops.startswith("0x") and va <= int(ops, 16) < va + len(code):
            ops = f"+{int(ops, 16) - va:03x}"  # a jump inside the function: the same form as the line it goes to
        lines.append(f"  +{ins.address - va:03x}  {ins.mnemonic:8}{ops}{note}")
    return lines + [f"  +{off:03x}  (table) +{table[off] - va:03x}" for off in sorted(table)]


# ---------------------------------------------------------------- compiled objects

class Obj:
    def __init__(self, path):
        d = self.d = Path(path).read_bytes()
        nsec, _, symoff, nsym = struct.unpack_from("<HIII", d, 2)
        strings = symoff + 18 * nsym
        self.secs = []
        references = set()
        unwind = set()
        for i in range(nsec):
            o = 20 + 40 * i
            size, raw, rel, _, nrel = struct.unpack_from("<IIIIH", d, o + 16)
            if struct.unpack_from("<I", d, o + 36)[0] & 0x01000000:
                die("object has too many relocations")
            relocs = [struct.unpack_from("<IIH", d, rel + 10 * j) for j in range(nrel)]
            self.secs.append((struct.unpack_from("<I", d, o + 36)[0], size, raw, relocs))
            section = d[o:o + 8].rstrip(b"\0")
            # .pdata records function boundaries, not uses of a helper.
            if section != b".pdata":
                references.update(s for _, s, _ in relocs)
            if section == b".xdata" and relocs:
                info = d[raw:raw + size]
                # A chained entry (flag 4) ends with the start, end and unwind data of the code it continues.
                chain = 4 + 2 * (info[2] + 1 & ~1) if info[0] >> 3 == 4 else size
                unwind.update(s for at, s, _ in relocs if not chain <= at < chain + 12)
        self.syms, i = {}, 0
        self.inline_copies = set()
        while i < nsym:
            o = symoff + 18 * i
            if d[o:o + 4] == b"\0\0\0\0":
                p = strings + struct.unpack_from("<I", d, o + 4)[0]
                name = d[p:d.index(b"\0", p)].decode()
            else:
                name = d[o:o + 8].rstrip(b"\0").decode()
            value, sec, typ, cls, aux = struct.unpack_from("<IhHBB", d, o + 8)
            self.syms[i] = (name, value, sec, typ, cls)
            # MSVC /Gy: the section definition's auxiliary record says SELECT_ANY
            # for inline copies, NODUPLICATES for ordinary out-of-line definitions.
            if name == ".text$mn" and cls == 3 and aux and d[o + 18 + 14] == 2:
                self.inline_copies.add(sec)
            i += 1 + aux

        self.inline_copies.difference_update(self.syms[s][2] for s in references)
        # We check /GS in the target, but cannot verify separate exception cleanups.
        if any(self.syms[s][0] != "__GSHandlerCheck" for s in unwind):
            self.inline_copies.clear()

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
    if len(re.findall(r"^[ \t]*//[ \t]*(?:address|name)[ \t]*:", text, re.M)) != 2:
        die("'// address:' and '// name:' must be there only once")
    uses = {}
    for use, addr in re.findall(r"^[ \t]*//[ \t]*uses[ \t]*:[ \t]*(\S+?)[ \t]*=[ \t]*(0x[0-9a-fA-F]+)[ \t]*$",
                                text, re.M):
        if uses.setdefault(use, int(addr, 16)) != int(addr, 16):
            die(f"'// uses: {use}' is there twice with different addresses")
    return int(m[1], 16), n[1], uses


def strip_raw(text):
    """The text without comments and strings, with '%:' left as written."""
    return TOKEN.sub(lambda m: " " if m["comment"] else '""' if m["text"] else m[0], text)


def strip(text, strings=False):
    """The text without comments, and without what is inside strings if asked. '%:' is another way to write '#'."""
    text = strip_raw(text) if strings else TOKEN.sub(lambda m: " " if m["comment"] else m[0], text)
    return text.replace("%:", "#")


def tricks(text, missing_ok=False):
    """What is refused in solved files, attempts and shared headers alike."""
    no_comments, bare = strip(text), strip(text, strings=True)
    bad = [f"{why}: '{m[0].strip()}'" for pat, why in BANNED for m in [re.search(pat, no_comments)] if m]
    # Without macros, a forbidden word cannot be hidden or assembled.
    m = re.search(r"#(?!\s*(include|pragma)\b)\s*\w*", bare)
    if m:
        bad.append(f"only #include and #pragma once/pack are allowed: '{m[0]}'")
    for name in re.findall(r"#\s*include\b[ \t]*([^\n]*)", no_comments):
        m = re.fullmatch(r'<intrin\.h>|"(core\.h|(?:types|methods)/\w+\.h)"', name.strip())
        if not m or (m[1] and not missing_ok and not (SRC / "include" / m[1]).is_file()):
            bad.append(f'only "core.h", "types/...", "methods/..." from src/include, or <intrin.h>: {name.strip()}')
    if re.search(r"\\[ \t\f\v]*$", text, re.M):
        bad.append("lines continued with a backslash")
    if "\0" in text:
        bad.append("NUL bytes")
    if re.search(r"\?\?[=/'()!<>-]", text) or re.search(r"<%|%>|<:(?!:)|(?<!:):>", bare) or "%:" in strip_raw(text):
        bad.append("digraphs and trigraphs")
    if re.search(r'\b(u8|u|U|L)?R"', bare):
        bad.append("raw strings")
    for m in re.finditer(r"\b_{1,2}declspec\b", bare):
        depth, args = 0, ""
        for c in bare[m.end():]:
            depth += (c == "(") - (c == ")")
            args += c
            if depth <= 0 and not c.isspace():
                break
        other = sorted(set(re.findall(r"[A-Za-z_]\w*", args)) - DECLSPECS)
        if other:
            bad.append(f"placing bytes by hand: __declspec {', '.join(other)}")
    if re.search(r"\b[A-Za-z]:[\\/]|[\w.]+@[\w.]+\.\w", text):
        bad.append("remove local paths and e-mail addresses")
    return bad


def lint(text):
    bad = tricks(text)
    # Words that may stand between 'class' and the name are taken out first.
    decl = re.sub(r"\b(_{1,2}declspec|alignas)\s*\((?:[^()]|\([^()]*\))*\)|\[\[.*?\]\]", " ",
                  strip(text, strings=True))
    core = (SRC / "include" / "core.h").read_text("utf-8")
    for m in re.finditer(r"\b(?:class|struct|union|enum(?:\s+class|\s+struct)?)\s+(\w+)"
                         r"(?:\s+(?:final|sealed|abstract))*\s*(?::(?!:)[^{;()]*)?\{"
                         r"|\busing\s+(\w+)\s*=|\btypedef\b[^;{}]*?\b(\w+)\s*;"
                         r"|\benum(?:\s+class|\s+struct)?\s+(\w+)\s*(?::(?!:)[^{;()]*)?;", decl):
        name = m[1] or m[2] or m[3] or m[4]
        if (SRC / "include" / "types" / f"{name}.h").exists():
            bad.append(f"{name} already exists: use #include \"types/{name}.h\"")
        elif re.search(rf"^(typedef .* {name};|.*\bstruct {name} \{{)", core, re.M):
            bad.append(f"{name} already exists: use #include \"core.h\"")
    return bad


def lint_headers():
    """Every file under src is where it belongs, and the shared headers follow the rules."""
    out = []
    for f in sorted(SRC.rglob("*")):
        if f.is_dir():
            continue
        path = f.relative_to(SRC).as_posix()
        if re.fullmatch(r"game/[0-9a-f]+\.cpp", path):
            continue  # checked one by one
        if not re.fullmatch(r"include/(core\.h|(types|methods)/(?!core\.h)[A-Za-z_]\w*\.h)", path):
            out.append(f"{path}: REFUSED not expected here")
            continue
        try:
            text = f.read_text("utf-8-sig")
        except UnicodeDecodeError:
            out.append(f"{path}: BAD FILE not UTF-8")
            continue
        if path == "include/core.h":
            text = text.replace(CORE_DEFINE, "", 1)
        else:
            # One class per file in types/, only declarations in methods/: nothing else can change what a field means.
            bare = re.sub(r"=\s*\{\s*\}", "", strip(text, strings=True))  # '= {}' is a default value, not a body
            # An enum needs no braces to take over a name: 'enum uint8 : signed char;'
            words = re.search(r"\b(typedef|using|namespace|enum)\b", bare)
            if bare.count("{") != path.startswith("include/types/") or words:
                out.append(f"{path}: REFUSED a types header holds one class with its fields, a methods header only "
                           "declarations")
        out += [f"{path}: REFUSED {b}" for b in tricks(text)]
    return out


def attempts_dir():
    return SRC.parent / "attempts"  # beside src, so nothing in src can include it


NOTE_LABELS = ("revision", "best clean score", "function", "certain", "guessed",
               "differences", "real cause", "calls that differ", "declaration conflicts",
               "tried", "next", "related")
NOTE_TODO = re.compile(r"\bTODO\b|<fill\b", re.I)


def find_note(addr):
    p = attempts_dir() / f"{addr:x}.md"
    return p if p.is_file() else None


def note_problems(text, addr):
    lines = [line.strip() for line in text.lstrip("\ufeff").splitlines() if line.strip()]
    out = []
    if not lines or not re.match(rf"^(?:#[ \t]+)?0x{addr:x}\b", lines[0], re.I):
        out.append(f"the first line must start with '0x{addr:x}' (or '# 0x{addr:x}')")
    if any(NOTE_TODO.search(line) for line in lines):
        out.append("fill in or remove every TODO template placeholder")
    if len(lines) > 40:
        out.append("keep the note short: at most 40 lines")
    for label in NOTE_LABELS:
        pat = re.compile(rf"^(?:[-*]\s*)?{re.escape(label)}\s*:\s*(.*)$", re.I)
        vals = [m.group(1).strip() for line in lines if (m := pat.match(line))]
        if not vals:
            out.append(f"missing '{label}:' line")
        elif any(not v for v in vals):
            out.append(f"fill in the empty '{label}:' line")
        elif label == "tried" and any("->" not in v for v in vals):
            out.append("each 'tried:' line needs 'idea -> what happened' (score before -> after when measured)")
    return out


def _git_revision():
    try:
        r = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--short", "HEAD"],
                           capture_output=True, text=True, timeout=10)
        return r.stdout.strip() if r.returncode == 0 and r.stdout.strip() else "unknown"
    except (OSError, subprocess.SubprocessError):
        return "unknown"


def _note_hints(r):
    return [h.strip() for h in (getattr(r, "hints", None) or []) if h and h.strip()]


def _note_differences(r):
    out = [f"{r.status}: {r.detail.splitlines()[0]}" if r.detail else r.status]
    hints = [h for h in _note_hints(r) if not h.startswith("Hints only:")]
    if hints:
        out += hints
    else:
        diff = [x for x in (r.lines or []) if x.startswith(("GAME", "YOURS"))]
        if diff:
            out.append(f"{len(diff)} GAME/YOURS diff lines; use check --full for the exact lines")
    return out


def _note_calls(r):
    hints = [h for h in _note_hints(r)
             if re.search(r"\bcalls?\b", h, re.I) and not h.startswith("Direct call targets agree")]
    if hints:
        return hints
    out = []
    for line in r.lines or []:
        if line.startswith(("GAME", "YOURS")) and re.search(r"\bcall\b", line):
            out.append(re.sub(r"^(?:GAME|YOURS)\s+", "", line).strip())
    if out:
        return out[:5] + ([f"... {len(out) - 5} more call lines (see check output)"] if len(out) > 5 else [])
    if r.status == "WRONG TARGET" and "call" in (r.detail or "").lower():
        return (r.detail or "").splitlines()[:3]
    return ["none found"]


def _note_conflicts(r):
    out = []
    for w in r.warnings or []:
        for line in w.splitlines():
            if line.startswith("WARNING: declaration conflicts"):
                out.append(line.strip())
            elif out and line.startswith("  "):
                out.append(line.strip())
    if not out:
        return ["none found"]
    if len(out) > 5:
        return out[:5] + [f"... {len(out) - 5} more conflict lines (see check output)"]
    return out


def _note_cause_estimate(r):
    if getattr(r, "hint", ""):
        return r.hint
    for h in _note_hints(r):
        if not h.startswith("Hints only:") and not h.startswith("Direct call targets agree"):
            return h
    if r.detail:
        return r.detail.splitlines()[0]
    return "inspect the exact diff with check --full"


def note_template(addr, funcs, r):
    row = funcs.get(addr, {})
    name = row.get("name") or "Unknown"
    score = r.summary or r.status
    lines = [f"# 0x{addr:x} {name}".rstrip(),
             f"- revision: {_git_revision()}",
             f"- best clean score: {score}; function size {row.get('size', '?')} bytes "
             f"(attempts/{addr:x}.cpp)",
             "- function: TODO: what it does in 2-3 sentences",
             "- certain: TODO: types, fields, names and inlined helpers you are sure of",
             "- guessed: TODO: what is guessed, or 'none'"]
    lines += [f"- differences: {x}" for x in _note_differences(r)]
    lines.append(f"- real cause: TODO: replace this estimate after checking: {_note_cause_estimate(r)}")
    lines += [f"- calls that differ: {x}" for x in _note_calls(r)]
    lines += [f"- declaration conflicts: {x}" for x in _note_conflicts(r)]
    lines += ["- tried: TODO: idea -> what happened (or scores before -> after)",
              "- next: TODO: most promising idea first",
              "- related: TODO: related functions with the same pattern, or 'none known'"]
    return "\n".join(lines) + "\n"


def lint_attempts(strict_notes=True):
    """attempts/ is not compiled into anything, but it is published like a solved file."""
    out, funcs, folder = [], functions(), attempts_dir()
    for f in sorted(folder.rglob("*")):
        if f.is_dir():
            continue
        path = "attempts/" + f.relative_to(folder).as_posix()
        if re.fullmatch(r"attempts/[0-9a-f]+\.md", path):
            try:
                text = f.read_text("utf-8-sig")
            except UnicodeDecodeError:
                out.append(f"{path}: BAD FILE not UTF-8")
                continue
            addr = int(f.stem, 16)
            if addr not in funcs:
                out.append(f"{path}: BAD FILE the file must be called after its address, which is in functions.csv")
            plain = re.sub(r"(?m)^#[ \t]+", "", text)
            out += [f"{path}: REFUSED {b}" for b in tricks(plain, missing_ok=True)]
            if strict_notes:
                out += [f"{path}: BAD FILE {b}" for b in note_problems(text, addr)]
            continue
        if re.fullmatch(r"attempts/[0-9a-f]+\.equiv", path):
            try:
                text = f.read_text("utf-8-sig")
            except UnicodeDecodeError:
                out.append(f"{path}: BAD FILE not UTF-8")
                continue
            if int(f.stem, 16) not in funcs:
                out.append(f"{path}: BAD FILE the file must be called after its address, which is in functions.csv")
            out += [f"{path}: REFUSED {b}" for b in tricks(text, missing_ok=True)]
            continue
        if not re.fullmatch(r"attempts/[0-9a-f]+\.cpp", path):
            out.append(f"{path}: REFUSED not expected here")
            continue
        try:
            text = f.read_text("utf-8-sig")
            va = header(text)[0]
        except UnicodeDecodeError:
            out.append(f"{path}: BAD FILE not UTF-8")
            continue
        except SystemExit as e:
            out.append(f"{path}: BAD FILE {e}")
            continue
        if va not in funcs or f.stem != f"{va:x}":
            out.append(f"{path}: BAD FILE the file must be called after its address, which is in functions.csv")
        # A header that is gone only makes an attempt stale.
        out += [f"{path}: REFUSED {b}" for b in tricks(text, missing_ok=True)]
    return out


def check_types():
    """All the class headers together must compile, also the ones no solved file uses yet."""
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "all_types.cpp"
        headers = sorted((SRC / "include/types").glob("*.h"))
        includes = "".join(f'#include "types/{p.name}"\n' for p in headers)
        src.write_text(includes * 2, "utf-8")
        ok, out = compile_file(src, Path(tmp) / "a.obj")
    return None if ok else out


def compile_file(src, obj, *extra):
    sys.path.insert(0, str(ROOT / "tools"))
    import get_compiler
    cl = get_compiler.find_cl()
    if not cl:
        die("compiler not installed. Run: python dds.py setup")
    inc = cl.parents[3] / "include"
    r = subprocess.run([str(cl), *FLAGS, *extra, "/X", f"/I{SRC / 'include'}", f"/I{inc}",
                        f"/I{ROOT / 'tools' / 'stub'}",
                        f"/Fo{obj}", str(src)], capture_output=True, text=True, errors="replace", timeout=120)
    return r.returncode == 0, (r.stdout + r.stderr).strip()


class Result:
    def __init__(self, status, detail="", lines=(), uses=None, symbol=None, refs=()):
        self.status, self.detail, self.lines, self.uses = status, detail, list(lines), uses or {}
        # Only for a match, with the full names the linker sees: (name, storage class) of the function itself, and
        # (offset, name, declared address) of everything it takes from elsewhere.
        self.symbol, self.refs = symbol, list(refs)
        self.warnings = []
        # Only for a file that compiles but does not match, checked with the game: the higher 'score', the closer.
        self.score, self.summary = None, ""
        self.hints = []
        # Hash of the compiled candidate and its declarations, used to invalidate equivalent records.
        self.compiled_hash, self.hint, self.hint_known = None, "", False
        self.unwind_problem, self.unwind_skipped = None, False

    @property
    def ok(self):
        return self.status == "MATCH"


def _result_field(result, name, default=None):
    return getattr(result, "__dict__", {}).get(name, default)


SYMBOL_WARNINGS = True


@contextlib.contextmanager
def symbol_warnings(enabled):
    global SYMBOL_WARNINGS
    old = SYMBOL_WARNINGS
    SYMBOL_WARNINGS = enabled
    try:
        yield
    finally:
        SYMBOL_WARNINGS = old


def check_file(src, funcs, game=None, *, explain=False):
    """MATCH only if every byte equals the game's, and every address points at the declared thing."""
    warnings = []
    r = compare(src, funcs, game, warnings, explain=explain)
    if SYMBOL_WARNINGS and not r.ok and r.symbol:
        warnings += draft_symbol_warnings(src, r, funcs)
    r.warnings = warnings
    return r


def compare(src, funcs, game, warnings, *, explain=False):
    data = src.read_bytes()
    try:
        text = data.decode("utf-8-sig").replace("\r\n", "\n").replace("\r", "\n")
    except UnicodeDecodeError:
        return Result("BAD FILE", "the file is not UTF-8")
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
        # A copy on its own, so the compiler finds no other files beside it.
        copy = Path(tmp) / src.name
        copy.write_bytes(data)
        ok, out = compile_file(copy, Path(tmp) / "a.obj")
        out = out.replace(tmp + os.sep, "")
        if not ok:
            return Result("DOES NOT COMPILE", out)
        warnings += [line for line in out.splitlines() if re.search(r"\bwarning [A-Z]+\d+", line)]
        obj = Obj(Path(tmp) / "a.obj")

    hits = [s for s in obj.syms.values()
            if s[2] > 0 and s[3] == 0x20 and name in (s[0], plain(s[0]))]
    if len(hits) != 1:
        have = sorted({plain(s[0]) for s in obj.syms.values() if s[2] > 0 and s[3] == 0x20})
        return Result("BAD FILE", f"'// name: {name}' must name exactly one function; the file has {have}")
    _, start, sec, _, _ = hits[0]
    # /Zc:inline- retains public copies even after inlining every constructor/destructor call.
    extra = sorted(plain(s[0]) for s in obj.syms.values()
                   if s[2] > 0 and s[3] == 0x20 and s[4] == 2 and s is not hits[0]
                   and not (s[2] != sec and s[2] in obj.inline_copies and s[0].startswith(("??0", "??1"))))
    if extra:
        return Result("REFUSED", "helpers must be 'static inline' or fully inlined constructors/destructors: "
                      + ", ".join(extra))
    cand = bytearray(obj.data(sec)[start:])
    relocs = [(off - start, sym, typ) for off, sym, typ in obj.secs[sec - 1][3] if off >= start]
    # A function calling itself: fill in the real distance, so it can only match the same call in the game.
    for off, sym, typ in relocs:
        if typ != 3 and obj.syms[sym][2] == sec and off + 4 <= len(cand):
            addend = struct.unpack_from("<i", cand, off)[0]
            struct.pack_into("<i", cand, off, obj.syms[sym][1] - start + addend - (off + typ))
    relocs = [r for r in relocs if not (r[2] != 3 and obj.syms[r[1]][2] == sec)]
    jt_relocs = [(o, s, t) for o, s, t in relocs if t == 3]
    other = [(o, s, t) for o, s, t in relocs if t != 3]
    if any(typ not in range(4, 10) for _, _, typ in other):
        return Result("NOT SUPPORTED", "this function uses a jump table or similar; the checker can't compare it yet")
    if any(obj.syms[s][2] != sec for _, s, _ in jt_relocs):
        return Result("NOT SUPPORTED", "this function uses a jump table or similar; the checker can't compare it yet")
    problems = undeclared(obj, relocs, uses) + wrong_names(funcs, va, name, uses)
    used, refs = set(), []
    for off, sym, _ in other:
        s = obj.syms[sym]
        if s[2] == 0 and s[0] not in RUNTIME:  # without an address it is undeclared, so this can't be a match
            refs.append((off, s[0], uses.get(s[0], uses.get(plain(s[0])))))
        used |= {s[0], plain(s[0])}
        if s[2] <= 0 or s[0].startswith(CONSTANTS):
            continue
        if obj.secs[s[2] - 1][0] & 0x20:  # code
            problems.append(f"{plain(s[0])} is defined in this file but was not inlined; only the game's own "
                            "functions can be called, declared with a '// uses:' line")
        else:
            problems.append(f"{plain(s[0])}: declare globals 'extern' with a '// uses:' line, don't define them here")
    problems += [f"'// uses: {n}' is not used by the code; delete the line" for n in uses if n not in used]
    if "__ImageBase" in used and not jt_relocs:
        problems.append("__ImageBase is only for the compiler's own jump tables")

    # Identity of the compiled candidate, before the game's addresses are filled in.
    digest = hashlib.sha256()
    digest.update(name.encode("utf-8") + b"\0" + bytes(cand))
    for off, sym, typ in sorted(relocs):
        s = obj.syms[sym]
        declared = uses.get(s[0], uses.get(plain(s[0])))
        digest.update(struct.pack("<iI", off, typ) + f"{s[0]}={declared}".encode("utf-8"))
    digest.update(repr(sorted(uses.items())).encode("utf-8"))
    compiled_hash = digest.hexdigest()

    def finished(result):
        result.compiled_hash = compiled_hash
        result.symbol, result.refs, result.uses = (hits[0][0], hits[0][4]), refs, uses
        return result

    match = Result("MATCH", uses=uses, symbol=(hits[0][0], hits[0][4]), refs=refs)
    match.compiled_hash = compiled_hash

    # split type-3 relocs: contiguous run at end = jump table entries, rest = RVA code refs
    jt_offsets = sorted(o for o, _, _ in jt_relocs)
    table_set = set()
    if jt_offsets:
        o = jt_offsets[-1]
        while o in jt_offsets:
            table_set.add(o)
            o -= 4
    jt_table = [(o, s, t) for o, s, t in jt_relocs if o in table_set]
    jt_code = [(o, s, t) for o, s, t in jt_relocs if o not in table_set]

    def no_game(result):
        result.unwind_skipped = True
        return finished(result)

    if game is None:
        jt = {}
        for off, sym, _ in jt_table:
            if off + 4 > len(cand):
                return no_game(Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}"))
            addend = struct.unpack_from("<i", cand, off)[0]
            target = obj.syms[sym][1] - start + addend
            if not 0 <= target < len(cand):
                return no_game(Result("NOT SUPPORTED", "jump table entry points outside the function"))
            jt[off] = target
        for off, sym, _ in jt_code:
            if off + 4 > len(cand):
                return no_game(Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}"))
            addend = struct.unpack_from("<i", cand, off)[0]
            rva = (obj.syms[sym][1] - start) + (va - BASE) + addend
            struct.pack_into("<I", cand, off, rva & 0xFFFFFFFF)
        if len(cand) == size and jump_table_hash(cand, 0, [o for o, _, _ in other], jt) == row["sha256"]:
            return no_game(Result("WRONG TARGET", "; ".join(problems))) if problems else match
        return no_game(Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}"))

    want = game.read(va, size)
    want_fields = address_fields(want, va)
    scalars = {o: c for o, c in constants(game, want, va, want_fields).items() if not c.startswith("= mask")}
    for off, sym, typ in other:
        if off not in want_fields or off + 4 > len(cand):
            continue
        addend = struct.unpack_from("<i", cand, off)[0]
        target = want_fields[off]
        bias = typ  # REL32 counts from the end of the field, REL32_1 one byte later, and so on
        thing = target if addend == 0 else target - addend
        s = obj.syms[sym]
        if RUNTIME.get(s[0], thing) != thing:
            problems.append(f"+{off:x}: the game uses 0x{thing:x} here, not {s[0]}")
        if s[2] <= 0 and off in scalars:
            problems.append(f"+{off:x}: the game reads the constant {scalars[off][2:]} here; "
                            "write the value in the code, not a name for it")
        if s[2] > 0:
            blob = obj.data(s[2])[s[1]:]
            if obj.secs[s[2] - 1][3]:
                problems.append(f"{s[0]}: data containing addresses can't be checked yet; declare it extern")
            elif game.read(thing, len(blob)) != blob or (
                    # "S" is also how the game's wide L"Se..." begins: a narrow text must not stand for a wide one.
                    s[0].startswith("??_C@_0") and len(blob) == 2
                    and re.fullmatch(rb"[\x20-\x7e]\0", game.read(thing + 2, 2) or b"")):
                problems.append(f"constant or text at +{off:x} differs from the game's at 0x{thing:x}")
        else:
            key = next((k for k in (s[0], plain(s[0])) if k in uses), None)
            if key and uses[key] != thing:
                problems.append(f"{key} is declared as 0x{uses[key]:x} but the game uses 0x{thing:x} "
                                f"{describe(game, funcs, thing)}")
        struct.pack_into("<i", cand, off, target - (va + off + bias))
    want_jt = jump_table_entries(want, va)
    for off, sym, _ in jt_table:
        if off + 4 > len(cand):
            continue
        addend = struct.unpack_from("<i", cand, off)[0]
        target = obj.syms[sym][1] - start + addend
        if off not in want_jt:
            problems.append(f"+{off:x}: jump table entry points somewhere unexpected")
            continue
        want_target = want_jt[off] - va
        if target != want_target:
            problems.append(f"+{off:x}: jump table entry goes to +{target:x}, game goes to +{want_target:x}")
        struct.pack_into("<I", cand, off, struct.unpack_from("<I", want, off)[0])
    for off, sym, _ in jt_code:
        if off + 4 > min(len(cand), len(want)):
            continue
        addend = struct.unpack_from("<i", cand, off)[0]
        want_val = struct.unpack_from("<I", want, off)[0]
        got_rva = (obj.syms[sym][1] - start) + (va - BASE) + addend
        if got_rva != want_val:
            problems.append(f"+{off:x}: jump table reference points somewhere unexpected")
        struct.pack_into("<I", cand, off, want_val)
    if bytes(cand) == want and not problems:
        return match

    a = show_lines(game, funcs, want, va, want_fields)

    def scored(result, matching):
        same = sum(x == y for x, y in zip(cand, want))
        result.score = (matching, same, -abs(len(cand) - size), -len(problems))
        result.summary = f"{same} of {size} bytes right, {matching} of {len(a)} instructions match"
        if explain:
            try:
                from tools.explain import hints
                result.hints = hints(game, funcs, va, want, want_fields, obj, hits[0], uses, data, src.name)
            except (Exception, SystemExit) as exc:  # even a failed listing must leave the exact diff available
                warnings.append(f"Hints unavailable: {exc}")
        return finished(result)

    if bytes(cand) == want:
        return scored(Result("WRONG TARGET", "; ".join(problems)), len(a))
    b = show_lines(game, funcs, bytes(cand), va, {o: want_fields[o] for o, _, _ in relocs if o in want_fields})
    bare = [re.sub(r"^  \+\w+", "", x) for x in a], [re.sub(r"^  \+\w+", "", x) for x in b]
    lines, matching = [], 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, *bare, autojunk=False).get_opcodes():
        if tag == "equal":
            matching += i2 - i1
            lines += ["      " + x for x in a[i1:i2]]
        else:
            lines += ["GAME  " + x for x in a[i1:i2]] + ["YOURS " + x for x in b[j1:j2]]
    same = sum(x == y for x, y in zip(cand, want))
    result = scored(Result("DIFFERENT", f"{len(cand)} bytes, the game has {size}; {same} bytes in the right place, "
                         f"{matching} of {len(a)} instructions match"
                         + ("".join("\n  " + p for p in problems)), lines), matching)
    result.hint_known = True
    if only_place_lines(lines):
        place_hint(result, src, va, game, size, obj, name)
    return result


# ---------------------------------------------------------------- exception table / unwind data

GS_HANDLER = 0x141e39a3c  # __GSHandlerCheck, the only handler any function of the goal has
# Other handlers (for example C++ scope tables) are not decoded: object symbol names cannot be
# matched to game addresses, so their identity always differs and the record is refused.


def unwind_info(read, handler, at, chain=None):
    """(prologue codes, handler, its data) or (codes, 'chained', target) of the UNWIND_INFO at 'at'."""
    head = read(at, 4)
    end = 4 + 2 * (head[2] + 1 & ~1)
    codes, flags = read(at, 4 + 2 * head[2]), head[0] >> 3
    if flags & 4:
        return codes, "chained", chain(at + end) if chain else None
    if flags & 3:
        who = handler(at + end)
        return codes, who, read(at + end + 4, 4) if who == GS_HANDLER else None
    return codes, None, None


def game_unwind(game, va, length):
    """[(start, end, info)] of every piece of the function, offsets from its first byte."""
    va_rva = va - BASE
    start, size = game.pdata
    table = game.read(BASE + start, size)
    entry = lambda i: struct.unpack_from("<III", table, 12 * i)  # noqa: E731

    def one(at, depth=0):
        if depth > 16:
            raise ValueError("unwind chain too deep")
        def handler(offset):
            return BASE + struct.unpack("<I", game.read(BASE + offset, 4))[0]
        def chain(pos):
            tb, te, ti = struct.unpack("<III", game.read(BASE + pos, 12))
            return tb - va_rva, te - va_rva, one(ti, depth + 1)
        return unwind_info(lambda a, n: game.read(BASE + a, n), handler, at, chain)

    lo, hi = 0, size // 12
    while lo < hi:
        mid = (lo + hi) // 2
        if entry(mid)[0] and entry(mid)[0] < va_rva:
            lo = mid + 1
        else:
            hi = mid
    end = va_rva + length
    out = []
    while lo < size // 12 and va_rva <= entry(lo)[0] < end:
        a, b, info = entry(lo)
        out.append((a - va_rva, b - va_rva, one(info)))
        lo += 1
    return out


def object_unwind(obj, name):
    _, start, sec, _, _ = next(s for s in obj.syms.values()
                               if s[2] > 0 and s[3] == 0x20 and name in (s[0], plain(s[0])))

    def section_info(x, at, depth=0):
        if depth > 16:
            raise ValueError("unwind chain too deep")
        data = obj.data(x)
        syms = [(off, obj.syms[sym]) for off, sym, _ in obj.secs[x - 1][3]]
        relocs = {off: s for off, s in syms}
        handlers = {off: s[0] for off, s in syms}

        def handler(offset):
            sym = handlers.get(offset)
            return GS_HANDLER if sym == "__GSHandlerCheck" else sym

        def chain(pos):
            fields = []
            for k in (0, 4, 8):
                s = relocs.get(pos + k)
                if not s:
                    raise ValueError("unwind chain relocation missing")
                fields.append((s[2], s[1] + struct.unpack_from("<I", data, pos + k)[0]))
            (bs, bo), (es, eo), (xs, xo) = fields
            if bs != sec or es != sec:
                raise ValueError("unwind chain leaves the function section")
            return bo - start, eo - start, section_info(xs, xo, depth + 1)

        return unwind_info(lambda a, n: data[a:a + n], handler, at, chain)

    out = []
    for i in range(len(obj.secs)):
        if obj.d[20 + 40 * i:28 + 40 * i].rstrip(b"\0") != b".pdata":
            continue
        data, relocs = obj.data(i + 1), {off: obj.syms[sym] for off, sym, _ in obj.secs[i][3]}
        for at in range(0, len(data) - 11, 12):
            a, b, info = (relocs[at + k][1] + struct.unpack_from("<I", data, at + k)[0] for k in (0, 4, 8))
            if relocs[at][2] != sec or a < start:
                continue
            x = relocs[at + 8][2]
            out.append((a - start, b - start, section_info(x, info)))
    return sorted(out, key=lambda e: e[:2])


def unwind_problem(src, va, game, length, obj=None, name=None):
    """dds.py proves every byte, length and address; this adds the function's exception table entries."""
    try:
        if obj is None:
            with tempfile.TemporaryDirectory() as tmp:
                copy = Path(tmp) / src.name
                copy.write_bytes(src.read_bytes())
                ok, _ = compile_file(copy, Path(tmp) / "a.obj")
                if not ok:
                    return "it did not compile a second time"
                obj = Obj(Path(tmp) / "a.obj")
        if name is None:
            name = header(src.read_text("utf-8-sig"))[1]
        ours = object_unwind(obj, name)
        want = game_unwind(game, va, length)
    except (Exception, SystemExit):
        return "its unwind data is missing or cannot be compared"
    if ours != want:
        return "its exception table (prologue, pieces or handler) differs from the game's"
    return None


def place_hint(result, src, va, game, size, obj=None, name=None):
    why = unwind_problem(src, va, game, size, obj, name)
    if why:
        result.unwind_problem = why
        result.hint = f"not equivalent: unwind data check failed: {why}"
    else:
        result.hint = ("only register/slot/address differences and unwind data match; "
                       "clean source and declarations still have to be checked "
                       "(a hint, not a match; never confirmation)")


PLACE_REG = re.compile(r"\b(?:[er]?(?:[abcd]x|[sd]i|[sb]p)|[abcd][lh]|[sd]il|[sb]pl|r\d+[dwb]?|xmm\d+)\b")
PLACE_STACK = re.compile(r"\[(?:rsp|rbp)(?: (?:[-+] 0x[0-9a-f]+|[-+] \d+))?\]")
PLACE_MEM = re.compile(r"\[([^\]]+)\]")


def _body(line):
    return re.sub(r"^  \+\w+\s+", "", line).split("   ;")[0].strip()


def _sort_mem(s):
    def mem(m):
        parts = [x.strip() for x in m[1].split("+")]
        if any("*" in x for x in parts):
            return "[" + " + ".join(parts) + "]"
        return "[" + " + ".join(sorted(parts)) + "]"
    return PLACE_MEM.sub(mem, s)


def _place_line(line):
    """One instruction with register names, stack displacements and bare base+index sums masked."""
    s = _body(line)
    if not s:
        return ""
    def width(reg):
        if reg.startswith("xmm"):
            return 16
        if reg[0] == "r" and len(reg) > 1 and reg[1].isdigit():
            return {"d": 4, "w": 2, "b": 1}.get(reg[-1], 8)
        return 4 if reg[0] == "e" else 1 if reg[-1] in "lh" else 2
    s = _sort_mem(PLACE_STACK.sub("[S]", s))
    s = PLACE_REG.sub(lambda m: m[0] if m[0] in ("rsp", "rbp", "esp", "ebp") else f"R{width(m[0])}", s)
    return re.sub(r"\s+", " ", s)


def only_place_lines(lines):
    """True if every GAME/YOURS block has paired lines differing only in the masked parts.
    Also rejects reordered register operands (a role swap) and conflicting stack-slot mappings."""
    i, seen = 0, False
    slots, slots_back = {}, {}
    while i < len(lines):
        if lines[i].startswith("GAME  "):
            game = []
            while i < len(lines) and lines[i].startswith("GAME  "):
                game.append(lines[i][6:]); i += 1
            yours = []
            while i < len(lines) and lines[i].startswith("YOURS "):
                yours.append(lines[i][6:]); i += 1
            if len(game) != len(yours) or not game:
                return False
            for g, y in zip(game, yours):
                if _place_line(g) != _place_line(y):
                    return False
                gt = PLACE_REG.findall(_sort_mem(_body(g)))
                yt = PLACE_REG.findall(_sort_mem(_body(y)))
                if gt != yt and sorted(gt) == sorted(yt):
                    return False
                gs, ys = PLACE_STACK.findall(_body(g)), PLACE_STACK.findall(_body(y))
                if len(gs) != len(ys):
                    return False
                for a, b in zip(gs, ys):
                    if slots.setdefault(a, b) != b or slots_back.setdefault(b, a) != a:
                        return False
                seen = True
        elif lines[i].startswith("YOURS "):
            return False
        else:
            i += 1
    return seen


def undeclared(obj, relocs, uses):
    out = []
    for _, sym, _ in relocs:
        name, _, sec, _, _ = obj.syms[sym]
        if sec == 0 and name == "__isa_available":
            out.append("the compiler turned your loop into vector code; the game's loop has another shape "
                       "(try a pointer loop)")
        elif sec == 0 and name not in RUNTIME and name not in uses and plain(name) not in uses:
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


def symbol_problems(checked):
    """Where solved files could not be linked together: [(path, result)] -> (problems, summary or '').

    Compare raw symbols with the definition, or across consumers of external functions and data.
    MSVC encodes type names but not their member layouts."""
    out, providers, owner = [], {}, {}
    checked = sorted(((p, r) for p, r in checked if r.ok), key=lambda x: (int(x[0].stem, 16), str(x[0])))
    for p, r in checked:
        if not r.symbol:
            out.append(f"{p.name}: its symbol was not recorded, so its callers can't be checked")
            continue
        providers.setdefault(int(p.stem, 16), []).append((p, *r.symbol))
        if r.symbol[1] == 2 and owner.setdefault(r.symbol[0], p) != p:
            out.append(f"{p.name}: {r.symbol[0]} is also defined by {owner[r.symbol[0]].name}")
    pairs, places = set(), 0
    external = {}
    for p, r in checked:
        wanted = {}  # (target, requested symbol): offsets
        for off, symbol, target in r.refs:
            if target is None:
                out.append(f"{p.name}: {symbol} at +{off:x} has no address, so it can't be checked")
            else:
                wanted.setdefault((target, symbol), []).append(off)
        for (target, symbol), offsets in sorted(wanted.items(), key=lambda x: (x[0][0], min(x[1]))):
            have = providers.get(target)
            if not have:
                sites = external.setdefault(target, {}).setdefault(symbol, [])
                sites.append(f"{p.name}: " + ", ".join(f"+{o:x}" for o in sorted(offsets)))
                continue
            if len(have) > 1:
                why = "is defined by several files: " + ", ".join(q.name for q, _, _ in have)
            elif have[0][2] != 2:
                why = f"is {have[0][1]} in {have[0][0].name}, which other files can't use (static or unnamed namespace)"
            elif have[0][1] != symbol:
                why = f"is {have[0][1]} in {have[0][0].name}"
            else:
                continue
            pairs.add((p, target))
            places += len(offsets)
            out.append(f"{p.name}: 0x{target:x} {why}\n  but {symbol} here, at "
                       + ", ".join(f"+{o:x}" for o in sorted(offsets)))
    for target, variants in sorted(external.items()):
        if len(variants) > 1:
            out.append(f"0x{target:x}: conflicting external declarations" + "".join(
                f"\n  {symbol} in {'; '.join(sites)}" for symbol, sites in sorted(variants.items())))
    summary = (f"{len(pairs)} caller/target pairs at {places} places don't fit: use the same return and parameter "
               "types in both files") if pairs else ""
    return out, summary


def solved_files():
    return sorted(p for p in SRC.glob("game/*.cpp") if re.fullmatch(r"[0-9a-f]+", p.stem))


def find_source(addr):
    return next((p for p in solved_files() if p.stem.lower() == f"{addr:x}"), None)


def attempt_files():
    return sorted(p for p in attempts_dir().glob("*.cpp") if re.fullmatch(r"[0-9a-f]+", p.stem))


def find_attempt(addr):
    return next((p for p in attempt_files() if p.stem == f"{addr:x}"), None)


SCORE_LINE = re.compile(r"^// attempt:.*\n", re.M)


def attempt_note(va, funcs, game):
    """What 'show' says about a saved attempt. The score is measured now, not read from the file."""
    p = find_attempt(va)
    if not p:
        return None
    if lint_headers() or lint_attempts(strict_notes=False):  # nothing is compiled then
        score = "not measured: run 'python dds.py verify'"
    else:
        with symbol_warnings(False):
            r = check_file(p, funcs, game)
        score = r.summary or ("matches" if r.ok else f"stale: {r.status}")
        if r.status == "WRONG TARGET":
            score += ", but a call, global, constant or name is wrong"
    return f"attempt saved: attempts/{p.name} ({score}); 'new' starts from it"


# ---------------------------------------------------------------- equivalent records (never counted as matches)

EQUIV_KEYS = {"address", "function", "state", "draft", "revision", "author", "reviewer",
              "draft-sha256", "inputs-sha256", "result-sha256"}
EQUIV_REQUIRED = ("address", "function", "state", "draft", "revision", "author",
                  "draft-sha256", "inputs-sha256", "result-sha256")


def norm_text(text):
    return text.replace("\r\n", "\n").replace("\r", "\n")


def text_hash(text):
    return hashlib.sha256(norm_text(text).encode("utf-8")).hexdigest()


def inputs_hash(draft_text):
    """Hash of the draft, the shared headers and the fixed compiler flags."""
    h = hashlib.sha256()
    h.update(norm_text(draft_text).encode("utf-8") + b"\0")
    inc = SRC / "include"
    if inc.is_dir():
        for p in sorted(inc.rglob("*.h")):
            if p.is_file():
                h.update(p.relative_to(inc).as_posix().encode("utf-8") + b"\0")
                h.update(norm_text(p.read_text("utf-8-sig", errors="replace")).encode("utf-8") + b"\0")
    h.update(" ".join(FLAGS).encode("utf-8"))
    return h.hexdigest()


def equiv_path(addr):
    return attempts_dir() / f"{addr:x}.equiv"


def equiv_files():
    folder = attempts_dir()
    if not folder.is_dir():
        return []
    return sorted(p for p in folder.glob("*.equiv") if re.fullmatch(r"[0-9a-f]+", p.stem))


def clean_draft_problems(text):
    out = [f"draft {b}" for b in tricks(text, missing_ok=True)]
    code = TOKEN.sub(lambda m: " " + "\n" * m[0].count("\n") if m["comment"] else '""' if m["text"] else m[0], text)
    out += [f"draft uses a trick: {kind}" for kind, pattern in TRICKS if pattern.search(code)]
    return out


def parse_equiv(text, addr):
    """(fields, differences, problems) for one record file."""
    fields, differences, problems, in_diff = {}, [], [], False
    for line in norm_text(text).lstrip("\ufeff").split("\n"):
        if in_diff:
            if line.strip():
                differences.append(line.strip())
            continue
        if line.strip() == "differences:":
            in_diff = True
            continue
        if not line.strip():
            continue
        m = re.fullmatch(r"([a-z0-9-]+):[ \t]*(.*)", line)
        if not m or m[1] not in EQUIV_KEYS:
            problems.append(f"bad line: {line.strip()[:60]}")
            continue
        key, value = m[1], m[2].strip()
        if key in fields:
            problems.append(f"{key} appears twice")
        fields[key] = value
    if not in_diff:
        problems.append("missing differences: section")
    elif not differences:
        problems.append("differences: section is empty")
    for key in EQUIV_REQUIRED:
        if key not in fields:
            problems.append(f"missing {key}")
    if fields.get("address", "").lower() != f"0x{addr:x}":
        problems.append(f"address must be 0x{addr:x}")
    if not fields.get("function", "").strip():
        problems.append("function is empty")
    state = fields.get("state", "")
    if state not in ("candidate", "confirmed"):
        problems.append("state must be candidate or confirmed")
    if fields.get("draft", "") != f"attempts/{addr:x}.cpp":
        problems.append(f"draft must be attempts/{addr:x}.cpp")
    if not re.fullmatch(r"[0-9a-fA-F]{7,40}", fields.get("revision", "")):
        problems.append("revision must be a commit hash")
    for key in ("draft-sha256", "inputs-sha256", "result-sha256"):
        if not re.fullmatch(r"[0-9a-f]{64}", fields.get(key, "")):
            problems.append(f"{key} must be a sha256 hash")
    author = fields.get("author", "").strip()
    if not author:
        problems.append("author is empty")
    reviewer = fields.get("reviewer", "pending").strip()
    if state == "confirmed":
        if not reviewer or reviewer.lower() in ("pending", "none", "unknown"):
            problems.append("confirmed needs a second reviewer")
        elif reviewer.lower() == author.lower():
            problems.append("reviewer must be a different agent from the author")
    return fields, differences, problems


def equiv_info(addr, funcs, result=None, checked=False):
    """Record state and validity; checked=True also compares the compiled result hash."""
    path = equiv_path(addr)
    if not path.is_file():
        return None
    info = {"address": addr, "path": path, "state": None, "valid": False, "problems": [], "fields": {},
            "unwind_skipped": False}
    try:
        text = path.read_text("utf-8-sig")
    except (UnicodeDecodeError, OSError):
        info["problems"].append("record is not readable UTF-8")
        return info
    fields, differences, problems = parse_equiv(text, addr)
    info["fields"], info["differences"] = fields, differences
    info["state"] = fields.get("state")
    draft = attempts_dir() / f"{addr:x}.cpp"
    if not draft.is_file():
        problems.append("draft attempts/%x.cpp is missing" % addr)
    else:
        try:
            draft_text = draft.read_text("utf-8-sig")
        except (UnicodeDecodeError, OSError):
            draft_text = None
            problems.append("draft is not readable UTF-8")
        if draft_text is not None:
            try:
                va, name, _ = header(draft_text)
                if va != addr:
                    problems.append("draft header has a different address")
                if fields.get("function") and fields.get("function") != name:
                    problems.append("function does not match the draft header")
            except SystemExit as e:
                problems.append(f"draft header is bad: {e}")
            if fields.get("draft-sha256") and fields["draft-sha256"] != text_hash(draft_text):
                problems.append("stale: the draft changed")
            if fields.get("inputs-sha256") and fields["inputs-sha256"] != inputs_hash(draft_text):
                problems.append("stale: a header, flag or draft changed")
            problems += clean_draft_problems(draft_text)
    if checked:
        if result is None or not getattr(result, "compiled_hash", None):
            problems.append("no compiled result for the draft")
        else:
            if result.ok:
                problems.append("draft matches now; move it to src/game and delete this record")
            elif result.status != "DIFFERENT":
                problems.append(f"draft is {result.status}, not an equivalent draft")
            else:
                why = _result_field(result, "unwind_problem")
                if why:
                    problems.append(f"unwind data differs or cannot be compared: {why}")
                elif getattr(result, "hint_known", False) and not result.hint:
                    problems.append("compiled result is not only register/slot/address differences")
            if _result_field(result, "unwind_skipped"):
                info["unwind_skipped"] = True
            if fields.get("result-sha256") and fields["result-sha256"] != result.compiled_hash:
                problems.append("stale: the compiled result changed")
    info["problems"] = problems
    info["valid"] = not problems
    return info


def equiv_all(funcs, results=None, checked=False):
    """confirmed, candidates, invalid records, and records for already solved functions."""
    confirmed, candidates, invalid, solved = [], [], {}, []
    for p in equiv_files():
        addr = int(p.stem, 16)
        if find_source(addr):
            solved.append(addr)
            continue
        r = (results or {}).get(addr)
        info = equiv_info(addr, funcs, r, checked)
        if not info:
            continue
        if info["valid"]:
            (confirmed if info["state"] == "confirmed" else candidates).append(info)
        else:
            invalid[addr] = info
    return {"confirmed": confirmed, "candidates": candidates, "invalid": invalid, "solved": solved}


def equiv_line(info):
    state = info["state"] or "invalid"
    text = f"equivalent {state} (not counted as match): attempts/{info['address']:x}.equiv"
    if info["valid"]:
        reviewer = info["fields"].get("reviewer", "pending")
        if state == "candidate":
            text += f"; reviewer: {reviewer}"
    else:
        text += "; invalid: " + "; ".join(info["problems"])
    if info.get("unwind_skipped"):
        text += "; unwind data not checked: no game was used"
    return text


def twins(funcs, va):
    """Game functions without a file that have the same code as va."""
    r = funcs.get(va)
    if not r or r["kind"] != "game":
        return []
    done = {int(p.stem, 16) for p in solved_files()}
    return sorted(v for v, f in funcs.items() if v != va and v not in done
                  and (f["kind"], f["sha256"], f["size"]) == ("game", r["sha256"], r["size"]))


def chosen_names(funcs):
    """{address: name} that solved files give to what functions.csv has no name for."""
    out = {}
    for p in solved_files():
        try:
            va, name, uses = header(p.read_text("utf-8-sig"))
        except (SystemExit, UnicodeDecodeError):
            continue  # 'verify' reports it
        for label, addr in [(name, va), *uses.items()]:
            if not funcs.get(addr, {}).get("name"):
                out.setdefault(addr, label)
    return out


def callers(game, funcs, targets):
    """{target: the listed functions that refer to it}."""
    near = {t - n for t in targets for n in (0, 1, 2, 4)}  # up to 4 bytes of the instruction can follow the address
    found = {t: [] for t in targets}
    for va, f in funcs.items():
        code = game.read(va, int(f["size"]))
        # Disassembling everything takes over a second: first see whether any four bytes lead to a target.
        if any(va + i + 4 + int.from_bytes(code[i:i + 4], "little", signed=True) in near for i in range(len(code) - 3)):
            for t in found.keys() & address_fields(code, va).values():
                found[t].append(va)
    return found


def print_twins(funcs, va):
    t = twins(funcs, va)
    if t:
        more = f" (+{len(t) - 8} more)" if len(t) > 8 else ""
        print("twins with no file yet: " + ", ".join(f"0x{v:x}" for v in t[:8]) + more)


# ---------------------------------------------------------------- declaration warnings (advice only)

def _shown_path(p):
    try:
        return p.resolve().relative_to(ROOT.resolve()).as_posix()
    except (ValueError, OSError):
        return p.name


def _symbol_header_digest():
    h = hashlib.sha256()
    inc = SRC / "include"
    if inc.is_dir():
        for p in sorted(inc.rglob("*.h")):
            if p.is_file():
                h.update(p.relative_to(inc).as_posix().encode("utf-8") + b"\0")
                h.update(norm_text(p.read_text("utf-8-sig", errors="replace")).encode("utf-8") + b"\0")
    h.update(" ".join(FLAGS).encode("utf-8"))
    return h.hexdigest()


def _symbol_text_hash(text, header_digest):
    return hashlib.sha256(norm_text(text).encode("utf-8") + b"\0" + header_digest.encode("utf-8")).hexdigest()


def _load_symbol_cache():
    try:
        data = json.loads((LOCAL / "symbol-cache.json").read_text("utf-8"))
    except (OSError, ValueError, TypeError):
        return {}
    return data if isinstance(data, dict) else {}


def _save_symbol_cache(cache):
    try:
        LOCAL.mkdir(exist_ok=True)
        tmp = LOCAL / "symbol-cache.json.tmp"
        tmp.write_text(json.dumps(cache), "utf-8")
        os.replace(tmp, LOCAL / "symbol-cache.json")
    except OSError:
        pass


def _compile_symbol_record(path, text, header_digest):
    """The linker-facing symbol and external references of one source, or None on failure."""
    try:
        va, name, uses = header(text)
        with tempfile.TemporaryDirectory() as tmp:
            copy = Path(tmp) / path.name
            copy.write_bytes(path.read_bytes())
            ok, _ = compile_file(copy, Path(tmp) / "a.obj")
            if not ok:
                return None
            obj = Obj(Path(tmp) / "a.obj")
    except (Exception, SystemExit):
        return None
    hits = [s for s in obj.syms.values() if s[2] > 0 and s[3] == 0x20 and name in (s[0], plain(s[0]))]
    if len(hits) != 1:
        return None
    symbol, start, sec, _, storage = hits[0]
    refs = []
    for off, isym, typ in obj.secs[sec - 1][3]:
        if off < start or typ == 3:
            continue
        s = obj.syms[isym]
        if s[2] == 0 and s[0] not in RUNTIME:
            target = uses.get(s[0], uses.get(plain(s[0])))
            if target is not None:
                refs.append([off - start, s[0], target])
    return {"hash": _symbol_text_hash(text, header_digest), "va": va, "symbol": symbol,
            "storage": storage, "refs": refs}


def _decl_signatures(text):
    """{name: {normalized prototype or extern line}} for local declarations; used only to skip safe compiles."""
    out = {}
    code = strip(text, strings=True)
    for line in code.splitlines():
        s = " ".join(line.split())
        if not s.endswith(";"):
            continue
        s = re.sub(r'^extern "C" ', "", s)
        m = re.match(r"^(?:extern\s+)?([A-Za-z_][\w:<>,\s*&]*?)\s+([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;$", s)
        if m and not any(x in m[1] for x in "=()."):
            ret = re.sub(r"\s+", "", re.sub(r"\b(class|struct)\b", "", m[1].replace("extern", "").strip()))
            out.setdefault(m[2], set()).add(f"fn:{ret}({','.join(signature(m[3]))})")
            continue
        m = re.match(r"^extern\s+(.*?)\s+([A-Za-z_]\w*)\s*;$", s)
        if m and not any(x in m[1] for x in "=()."):
            typ = re.sub(r"\s+", "", re.sub(r"\b(class|struct)\b", "", m[1]))
            out.setdefault(m[2], set()).add(f"var:{typ}")
    return out


def _label_at(uses, target):
    return next((label for label, addr in uses.items() if addr == target), None)


def _same_declaration(draft_text, draft_uses, sigs, other_text, other_uses, other_sigs, target):
    a, b = _label_at(draft_uses, target), _label_at(other_uses, target)
    if not a or not b:
        return False
    if a != b or not re.fullmatch(r"[A-Za-z_]\w*(?:::\w+)*", a):
        return False
    # Anonymous namespace types get a different mangled tag in every source file.
    if re.search(r"\bnamespace\s*\{", strip(draft_text, strings=True)) or \
       re.search(r"\bnamespace\s*\{", strip(other_text, strings=True)):
        return False
    sa, sb = sigs.get(a), other_sigs.get(b)
    return bool(sa and sb and sa == sb)


def _source_index(exclude):
    solved_paths, attempt_paths = solved_files(), attempt_files()
    solved_set = set(p.resolve() for p in solved_paths)
    meta, by_addr_solved, by_addr_attempt = {}, {}, {}
    uses_solved, uses_attempt = {}, {}
    for p in solved_paths + attempt_paths:
        if exclude and p.resolve() == exclude.resolve():
            continue
        try:
            text = p.read_text("utf-8-sig")
            va, name, uses = header(text)
        except (SystemExit, OSError, UnicodeDecodeError):
            continue
        meta[p] = (va, name, uses, text)
        is_solved = p.resolve() in solved_set
        (by_addr_solved if is_solved else by_addr_attempt).setdefault(va, p)
        index = uses_solved if is_solved else uses_attempt
        for addr in set(uses.values()):
            index.setdefault(addr, []).append(p)
    return meta, by_addr_solved, by_addr_attempt, uses_solved, uses_attempt


def draft_symbol_warnings(src, result, funcs):
    """Warnings when a draft's declarations or references disagree with solved code or other drafts."""
    try:
        draft_text = src.read_text("utf-8-sig")
        draft_va, draft_name, draft_uses = header(draft_text)
    except (SystemExit, OSError, UnicodeDecodeError):
        return []
    if not result.symbol:
        return []
    draft_refs = [(off, sym, target) for off, sym, target in result.refs if target is not None]
    header_digest = _symbol_header_digest()
    cache = _load_symbol_cache()
    meta, by_addr_solved, by_addr_attempt, uses_solved, uses_attempt = _source_index(src)
    targets = sorted({target for _, _, target in draft_refs})
    sig_cache = {}

    def sigs_for(p):
        if p not in sig_cache:
            sig_cache[p] = _decl_signatures(meta[p][3])
        return sig_cache[p]

    def cache_entry(p):
        text = meta[p][3]
        h = _symbol_text_hash(text, header_digest)
        ent = cache.get(str(p.resolve()))
        return ent if isinstance(ent, dict) and ent.get("hash") == h and "symbol" in ent else None

    draft_sigs = _decl_signatures(draft_text)
    needed = set()

    def may_differ(p, target):
        return not _same_declaration(draft_text, draft_uses, draft_sigs, meta[p][3], meta[p][2], sigs_for(p), target)

    # References to providers, with consumers on the other side of the link.
    for target in targets:
        if target in by_addr_solved:
            needed.add(by_addr_solved[target])
        elif target in by_addr_attempt:
            needed.add(by_addr_attempt[target])
            for p in uses_solved.get(target, []):
                needed.add(p)
        else:
            solved_refs = uses_solved.get(target, [])
            if solved_refs:
                pick = next((p for p in sorted(solved_refs)
                             if not _same_declaration(draft_text, draft_uses, draft_sigs,
                                                      meta[p][3], meta[p][2], sigs_for(p), target)),
                            next((p for p in sorted(solved_refs) if sigs_for(p)), solved_refs[0]))
                if may_differ(pick, target):
                    needed.add(pick)
            else:
                for p in uses_attempt.get(target, []):
                    if p not in (src,):
                        if may_differ(p, target):
                            needed.add(p)
    # Files that refer to this draft's own address.
    for p in uses_solved.get(draft_va, []) + uses_attempt.get(draft_va, []):
        needed.add(p)

    records = {}
    missing = []
    for p in needed:
        ent = cache_entry(p)
        if ent:
            records[p] = ent
        else:
            missing.append(p)
    if missing:
        def work(p):
            return p, _compile_symbol_record(p, meta[p][3], header_digest)
        if len(missing) > 1:
            with ThreadPoolExecutor(2) as ex:
                done = list(ex.map(work, missing))
        else:
            done = [work(missing[0])]
        for p, ent in done:
            if ent:
                records[p] = ent
                cache[str(p.resolve())] = ent
    if missing and any(p in records for p, _ in done):
        _save_symbol_cache(cache)

    draft_rel = _shown_path(src)
    draft_sym = result.symbol[0]
    solved_lines, draft_lines = [], []

    def add(lines, text):
        if text not in lines:
            lines.append(text)

    def by_symbol(pairs):
        out = {}
        for off, sym in pairs:
            out.setdefault(sym, []).append(off)
        return out

    def offsets(offs):
        return ", ".join(f"+{off:x}" for off in sorted(set(offs)))

    for target in targets:
        draft_at = [(off, sym) for off, sym, t in draft_refs if t == target]
        if target in by_addr_solved:
            p = by_addr_solved[target]
            rec = records.get(p)
            if rec:
                for sym, offs in by_symbol(draft_at).items():
                    if rec["storage"] != 2 or rec["symbol"] != sym:
                        add(solved_lines, f"{draft_rel}: 0x{target:x} is {rec['symbol']} in {_shown_path(p)}\n"
                                           f"    but {sym} here, at {offsets(offs)}")
        elif target in by_addr_attempt:
            p = by_addr_attempt[target]
            rec = records.get(p)
            if rec:
                for sym, offs in by_symbol(draft_at).items():
                    if rec["storage"] != 2 or rec["symbol"] != sym:
                        add(draft_lines, f"{draft_rel}: 0x{target:x} is {rec['symbol']} in {_shown_path(p)}\n"
                                         f"    but {sym} here, at {offsets(offs)}")
        else:
            solved_refs = uses_solved.get(target, [])
            if solved_refs:
                for p in solved_refs:
                    rec = records.get(p)
                    if not rec:
                        continue
                    other = [(off, sym) for off, sym, t in rec["refs"] if t == target]
                    if other:
                        for omap_sym, ooffs in by_symbol(other).items():
                            for dsym, doffs in by_symbol(draft_at).items():
                                if omap_sym != dsym:
                                    add(solved_lines, f"0x{target:x}: solved code uses {omap_sym} in "
                                                      f"{_shown_path(p)} at {offsets(ooffs)}, but {draft_rel} "
                                                      f"uses {dsym} at {offsets(doffs)}")
                        break  # solved files agree; one witness is enough
            else:
                variants = {}
                for p in uses_attempt.get(target, []):
                    rec = records.get(p)
                    if not rec:
                        continue
                    for off, sym, t in rec["refs"]:
                        if t == target:
                            variants.setdefault(sym, set()).add(_shown_path(p))
                if variants:
                    draft_variants = {sym for _, sym in draft_at}
                    if any(sym not in draft_variants for sym in variants) or len(draft_variants) > 1:
                        pieces = [f"{sym} in {', '.join(sorted(files))}" for sym, files in sorted(variants.items())]
                        draft_offs = offsets([off for off, _ in draft_at])
                        add(draft_lines, f"0x{target:x}: drafts disagree: {draft_rel} uses "
                                         f"{', '.join(sorted(draft_variants))} ({draft_offs}); " + "; ".join(pieces))

    for p in uses_solved.get(draft_va, []) + uses_attempt.get(draft_va, []):
        rec = records.get(p)
        if not rec:
            continue
        other = [(off, sym) for off, sym, target in rec["refs"] if target == draft_va]
        for sym, offs in by_symbol(other).items():
            if result.symbol[1] != 2 or sym != draft_sym:
                line = (f"{_shown_path(p)}: 0x{draft_va:x} is {draft_sym} in {draft_rel}\n"
                        f"    but {sym} here, at {offsets(offs)}")
                add(solved_lines if p in uses_solved.get(draft_va, []) else draft_lines, line)

    out = []
    if solved_lines:
        out.append("WARNING: declaration conflicts with solved code (warning only; status and score unchanged):")
        out += ["  " + line.replace("\n", "\n  ") for line in solved_lines]
    if draft_lines:
        out.append("WARNING: declaration conflicts with other drafts (warning only; status and score unchanged):")
        out += ["  " + line.replace("\n", "\n  ") for line in draft_lines]
    return out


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
    example = SRC / "game" / "140477230.cpp"  # it has calls and a constant
    r = check_file(example, functions(), load_game())
    if not r.ok:
        die(f"test function {example.name} did not match: {r.status} {r.detail}")
    print("checker   ok")
    print("\nReady. Next: python dds.py next")


PR_API = "https://api.github.com/repos/mauselol/DrugDealerSim1Decomp/pulls"
PR_TIMEOUT = 5
PR_LIMIT = 30  # file lists read: each is one request, and GitHub allows few without a login
FETCH_LIMIT = 10_000_000  # bytes: 100 pull requests, or 100 files with their patches, fit well inside


def fetch_json(url):
    try:
        req = urllib.request.Request(url, headers={"User-Agent": "dds.py"})
        with urllib.request.urlopen(req, timeout=PR_TIMEOUT) as r:
            return json.loads(r.read(FETCH_LIMIT).decode("utf-8"))
    except Exception:  # GitHub allows few requests without a login; use the one from 'gh' if it is there
        gh = shutil.which("gh")
        if not gh:
            raise
        path = url.removeprefix("https://api.github.com/")
        r = subprocess.run([gh, "api", path], capture_output=True, text=True, encoding="utf-8", timeout=PR_TIMEOUT)
        if r.returncode != 0:
            raise
        return json.loads(r.stdout)


def open_pr_addresses(funcs):
    """(addresses in funcs that open pull requests name, what to tell the user if not all were checked or None)."""
    try:
        pulls = fetch_json(PR_API + "?state=open&per_page=100")
        found = {int(x, 16) for pr in pulls for x in re.findall(r"0x[0-9a-fA-F]+", pr["title"])}
        first = pulls[:PR_LIMIT]
    except Exception:
        return set(), "could not check open pull requests"
    complete = len(pulls) <= PR_LIMIT
    for pr in first:
        try:
            files = fetch_json(f"{PR_API}/{int(pr['number'])}/files?per_page=100")
            names = [re.fullmatch(r"src/game/([0-9a-fA-F]+)\.cpp", f["filename"]) for f in files]
        except Exception:
            complete = False
            continue
        complete = complete and len(files) < 100  # a full page: there may be more
        found |= {int(m[1], 16) for m in names if m}
    return found & set(funcs), None if complete else "could not check all open pull requests"


def missing_instructions(text):
    """How many instructions a saved attempt's '// attempt:' line says are still wrong, or None."""
    m = re.search(r"^// attempt:.*?(\d+) of (\d+) instructions match", text, re.M)
    return int(m[2]) - int(m[1]) if m else None


def cmd_next(a):
    funcs = functions()
    done = {int(p.stem, 16) for p in solved_files()}
    game = {va: r for va, r in funcs.items() if r["kind"] == "game"}
    eq = equiv_all(funcs)
    confirmed_eq = {i["address"] for i in eq["confirmed"]}
    candidate_eq = {i["address"] for i in eq["candidates"]}
    include_equiv = getattr(a, "include_equivalent", False) is True
    taken, problem = open_pr_addresses(game)
    if problem:
        print(problem)
    wanted = [va for va, r in game.items() if va not in done and a.min <= int(r["size"]) <= a.max
              and (include_equiv or va not in confirmed_eq)]
    todo = sorted((game[va] for va in wanted if va not in taken), key=lambda r: int(r["size"]))
    skipped = len(wanted) - len(todo)
    if a.closest:
        left = {}
        for r in todo:
            path = find_attempt(int(r["address"], 16))
            n = missing_instructions(path.read_text("utf-8-sig")) if path else None
            if n is not None:
                left[r["address"]] = n
        for r in sorted((r for r in todo if r["address"] in left), key=lambda r: left[r["address"]])[:a.count]:
            va = int(r["address"], 16)
            tags = []
            if find_note(va):
                tags.append(f"note: attempts/{va:x}.md")
            if va in confirmed_eq:
                tags.append("equivalent confirmed")
            elif va in candidate_eq:
                tags.append("equivalent candidate")
            tag = f"  ({', '.join(tags)})" if tags else ""
            print(f"{r['address']}  {r['size']:>5} bytes  {left[r['address']]:>3} instructions off  "
                  f"{r['name'] or '(no name known)'}{tag}")
        if skipped:
            print(f"\n{skipped} skipped because they are in open pull requests or confirmed equivalent")
        print("\nScores are as saved; 'show' measures again. Read one with: python dds.py show ADDR")
        return
    # A random pick from the easy end, so two people rarely start on the same one.
    pick = sorted(random.sample(todo[:max(60, a.count)], min(a.count, len(todo))), key=lambda r: int(r["size"]))
    for r in pick:
        va = int(r["address"], 16)
        marks = []
        if find_attempt(va):
            marks.append("attempt saved")
        if find_note(va):
            marks.append(f"note: attempts/{va:x}.md")
        if va in confirmed_eq:
            marks.append("equivalent confirmed")
        elif va in candidate_eq:
            marks.append("equivalent candidate")
        mark = f"  ({', '.join(marks)})" if marks else ""
        print(f"{r['address']}  {r['size']:>5} bytes  {r['name'] or '(no name known)'}{mark}")
    have = len(done & set(game))
    if skipped:
        print(f"\n{skipped} skipped because they are in open pull requests or confirmed equivalent")
    print(f"\n{have} have a file (verify says which match), {len(game) - have} have none. "
          "Read one with: python dds.py show ADDR")


def worked_out_size(code, va):
    """The length of a function nothing records: up to a ret or an outgoing jmp that no earlier
    forward branch goes past. 'code' is everything it could be. None if the end is not in there."""
    def another(t):  # outside what we may look at, or looks like the start of the next function
        return not va <= t < va + len(code) or (t % 16 == 0 and t > va and code[t - va - 1] in (0xC3, 0xCC))

    far = va  # the furthest place inside the function that something jumps to
    for ins in disasm(code, va):
        end = ins.address + ins.size
        if ins.mnemonic == "int3" and ins.address >= far:
            return ins.address - va or None
        jump = ins.mnemonic.startswith("j")
        target = ins.operands[0].imm if jump and ins.op_str.startswith("0x") else None
        # An unconditional jmp with padding after it is the last instruction, wherever it goes.
        last = ins.mnemonic == "jmp" and (target is None or another(target) or code[end - va:end - va + 1] == b"\xcc")
        if target is not None and not last and not another(target):
            far = max(far, target)
        if (last or ins.mnemonic == "ret") and end > far:
            return end - va
    return None


def first_piece(game, start, unwind):
    """A long function has several entries in the exe's table; the later ones lead back to the first."""
    while True:
        info = game.read(BASE + unwind, 4)
        if not info[0] >> 3 & 4:  # not chained
            return start
        start, _, unwind = struct.unpack("<III", game.read(BASE + unwind + 4 + 2 * (info[2] + 1 & ~1), 12))
        start += BASE


def outside(game, funcs, va):
    """A function that is not on our list, such as engine code."""
    rva, size = game.pdata
    table = [(BASE + s, BASE + e, u) for s, e, u in struct.iter_unpack("<III", game.read(BASE + rva, size - size % 12))]
    known = [(s, e) for s, e, _ in table] + [(v, v + int(r["size"])) for v, r in funcs.items()]
    for start, end in known:
        if start < va < end:
            die(f"0x{va:x} is in the middle of the function at 0x{start:x}; show that one")
    for i, (start, end, unwind) in enumerate(table):
        if start == va:
            first = first_piece(game, start, unwind)
            for s, e, u in table[i + 1:]:
                if s != end or first_piece(game, s, u) != first:
                    break
                end = e
            what = "size from the exe's table" if first == va else f"a piece of the function at 0x{first:x}"
            return {"size": end - start, "name": f"(not on our list; {what})"}
    vsize, start, raw, _ = game.secs[0]  # the code
    if not BASE + start <= va < BASE + start + min(vsize, raw):
        return None
    # A small function without an entry in the exe's table. It cannot reach into the next known one.
    stop = min([va + 4096, BASE + start + min(vsize, raw)] + [s for s, _ in known if s > va])
    size = worked_out_size(game.read(va, stop - va), va)
    if not size:
        return None
    return {"size": size, "name": "(not on our list; where it ends is worked out from the code, not known)"}


def cmd_show(a):
    funcs, game = functions(), load_game()
    ours = chosen_names(funcs)
    rows = {va: funcs.get(va) or outside(game, funcs, va) or die(f"no function known at 0x{va:x}") for va in a.addr}
    used = callers(game, funcs, rows) if a.callers else {}
    for i, (va, r) in enumerate(rows.items()):
        name = r["name"] or "(no name known)"
        if va in ours:
            name += "  " + describe(game, funcs, va, ours)
        print(("\n" if i else "") + f"0x{va:x}  {r['size']} bytes  {name}")
        print("\n".join(show_lines(game, funcs, game.read(va, int(r["size"])), va, ours=ours)))
        note = attempt_note(va, funcs, game)
        if note:
            print(note)
        handover = find_note(va)
        if handover:
            print(f"handover note: attempts/{handover.name}")
            text = handover.read_text("utf-8-sig", errors="replace").rstrip()
            if text:
                print(text)
        eq = equiv_info(va, funcs)
        if eq:
            print(equiv_line(eq))
        print_twins(funcs, va)
        if a.callers:
            print("used by:")
            for v in used[va]:
                print(f"  0x{v:x} {funcs[v]['name']}")


def cmd_new(a):
    funcs, game = functions(), load_game()
    if a.addr not in funcs:
        die("that address is not in functions.csv")
    if find_source(a.addr):
        die(f"already exists: {find_source(a.addr).relative_to(ROOT)}")
    r = funcs[a.addr]
    path = SRC / "game" / f"{a.addr:x}.cpp"
    path.parent.mkdir(parents=True, exist_ok=True)
    kept = find_attempt(a.addr)
    if kept:
        path.write_text(SCORE_LINE.sub("", kept.read_text("utf-8-sig")), "utf-8", newline="\n")
        print(f"created {path.relative_to(ROOT)} from the saved attempt attempts/{kept.name}")
        return
    code = game.read(a.addr, int(r["size"]))
    fields = address_fields(code, a.addr)
    values = {fields[o] for o in constants(game, code, a.addr, fields)}
    targets = sorted(set(fields.values()) - values)
    ours = chosen_names(funcs)
    notes = "".join(f"// target 0x{t:x} {describe(game, funcs, t, ours)}\n" for t in targets)
    name = r["name"] or ours.get(a.addr) or "RenameMe"
    own = "// The name is ours, from another solved file, not the game's.\n" if a.addr in ours else ""
    cls = name.rpartition("::")[0]
    include = f"types/{cls}.h" if (SRC / "include" / "types" / f"{cls}.h").exists() else "core.h"
    path.write_text(f"// address: 0x{a.addr:x}\n// name: {name}\n{own}"
                    + (f"//\n// Things this function touches. Turn each one you declare yourself into a line like\n"
                       f"//   uses: TheName = 0x...\n// and delete the rest.\n{notes}" if notes else "")
                    + f"#include \"{include}\"\n\nvoid {name}()\n{{\n}}\n", "utf-8", newline="\n")
    if cls:
        print(f"declare the method in src/include/methods/{cls}.h")
    print(f"created {path.relative_to(ROOT)}")


def cmd_check(a):
    src = find_source(a.addr) or die("no source file yet. Run: python dds.py new ADDR")
    headers = lint_headers() + lint_attempts(strict_notes=False)
    if headers:  # nothing is compiled: an error message could show what a bad header pulls in
        print("\n".join(headers))
        return 1
    funcs = functions()
    r = check_file(src, funcs, load_game(), explain=True)
    print(r.status + (f": {r.detail}" if r.detail else ""))
    if r.hints:
        print("\n".join(r.hints))
    if r.lines and (a.full or not r.hints):
        print("\n".join(r.lines))
    elif r.lines:
        print(f"{len(r.lines)} diff lines hidden; use --full for the exact GAME/YOURS diff.")
    if r.warnings:
        print("\n".join(r.warnings))
    if r.hint:
        print("HINT: " + r.hint)
    if r.ok:
        print_twins(funcs, a.addr)
    return 0 if r.ok else 1


def cmd_save(a):
    src = find_source(a.addr) or die(f"no src/game/{a.addr:x}.cpp to save")
    problems = lint_headers() + lint_attempts(strict_notes=False)
    if problems:
        print("\n".join(problems))
        return 1
    funcs, game = functions(), load_game()
    r = check_file(src, funcs, game, explain=True)
    if r.ok:
        die("not saved: it matches, so the function is solved. Keep the file in src/game")
    if not r.score:
        die(f"not saved: {r.status}: {r.detail}")
    if r.warnings:
        print("\n".join(r.warnings))
    kept = attempts_dir() / f"{a.addr:x}.cpp"
    name = f"attempts/{kept.name}"
    if kept.exists():
        with symbol_warnings(False):
            old = check_file(kept, funcs, game)
        if old.ok:
            die(f"not saved: {name} already matches. Copy it to src/game and check it")
        if old.score and r.score <= old.score:
            print(f"kept the old attempt ({old.summary}): yours is not better ({r.summary}).\n"
                  f"Your file is still src/game/{src.name}; delete it.")
            return 1
        print(f"yours is better ({r.summary}) than the old attempt "
              f"({old.summary or 'stale: ' + old.status}); replacing it")
    text = SCORE_LINE.sub("", src.read_text("utf-8-sig"))
    text = re.sub(r"^// name:.*$", lambda m: f"{m[0]}\n// attempt: {r.summary}", text, count=1, flags=re.M)
    kept.parent.mkdir(exist_ok=True)
    kept.write_text(text, "utf-8", newline="\n")
    src.unlink()
    print(f"saved {name}: {r.summary}")
    note = attempts_dir() / f"{a.addr:x}.md"
    if note.is_file():
        print(f"kept attempts/{note.name}; update it for this draft")
    else:
        note.write_text(note_template(a.addr, funcs, r), "utf-8", newline="\n")
        print(f"created attempts/{note.name}; fill in every TODO before committing")


def cmd_verify(a):
    funcs = functions()
    game = None if a.ci else load_game()
    headers = lint_headers() + lint_attempts()
    if headers:
        print("\n".join(headers))
        print(f"{len(headers)} problems in src or attempts; nothing was compiled")
        return 1
    broken = check_types()
    files = solved_files()
    with symbol_warnings(False), ThreadPoolExecutor(4) as ex:
        results = list(ex.map(lambda p: check_file(p, funcs, game), files))
    bad = [(p, r) for p, r in zip(files, results) if not r.ok]
    for p, r in bad:
        print(f"{p.relative_to(SRC).as_posix()}: {r.status} {r.detail}")
    if broken:
        bad.append(None)
        print(f"src/include/types: DOES NOT COMPILE\n{broken}")
    names, places = {}, {}
    for p, r in zip(files, results):
        own = {header(p.read_text("utf-8-sig"))[1]: int(p.stem, 16)} if r.ok else {}
        for name, addr in {**r.uses, **own}.items():
            if names.setdefault(name, addr) != addr:
                bad.append((p, r))
                print(f"{p.name}: {name} is 0x{addr:x} here but 0x{names[name]:x} elsewhere")
            elif places.setdefault(addr, name) != name:
                bad.append((p, r))
                print(f"{p.name}: 0x{addr:x} is {name} here but {places[addr]} elsewhere")
    good = [int(p.stem, 16) for p, r in zip(files, results) if r.ok]
    if len(set(good)) != len(good):
        bad.append(None)
        print("two files solve the same function")
    unlinkable, summary = symbol_problems(zip(files, results))
    bad += unlinkable
    print("\n".join(unlinkable + [summary] * bool(summary)), end="\n" if unlinkable else "")
    # Attempts are only reported: they never count, and a header change may leave one behind.
    attempt_results = {}
    with symbol_warnings(False):
        for p in attempt_files():
            addr = int(p.stem, 16)
            if addr in good:
                print(f"attempts/{p.name}: this function is solved now; delete the attempt")
                continue
            r = check_file(p, funcs, game)
            attempt_results[addr] = r
            if r.ok:
                print(f"attempts/{p.name}: " + ("the code bytes match; check it with the game" if a.ci else
                                                "it matches; move it to src/game"))
            elif r.status not in ("DIFFERENT", "WRONG TARGET"):
                print(f"attempts/{p.name}: stale, it no longer checks ({r.status}); not counted as a problem")
    eq = equiv_all(funcs, attempt_results, checked=True)
    for addr in eq["solved"]:
        bad.append(None)
        print(f"attempts/{addr:x}.equiv: this function matches now; delete the equivalent record")
    skipped = "; unwind data not checked: no game was used"
    for addr, info in sorted(eq["invalid"].items()):
        bad.append(None)
        print(f"attempts/{addr:x}.equiv: " + "; ".join(info["problems"])
              + (skipped if info.get("unwind_skipped") else ""))
    for info in eq["confirmed"]:
        print(f"equivalent confirmed (not counted as match): 0x{info['address']:x} "
              f"{info['fields'].get('function', '')}" + (skipped if info.get("unwind_skipped") else ""))
    for info in eq["candidates"]:
        print(f"equivalent candidate (not counted as match): 0x{info['address']:x} "
              f"{info['fields'].get('function', '')}" + (skipped if info.get("unwind_skipped") else ""))
    listed = {va: r for va, r in funcs.items() if r["kind"] == "game"}
    good = [v for v in good if v in listed]
    size = sum(int(funcs[v]["size"]) for v in good)
    total = sum(int(r["size"]) for r in listed.values())
    print(f"{len(good)} of {len(listed)} game functions match ({size / total:.2%} of the listed code); {len(bad)} problems")
    print(f"equivalent (not counted as matches): {len(eq['confirmed'])} confirmed, {len(eq['candidates'])} candidate")
    return 1 if bad else 0


def cmd_equiv(a):
    funcs = functions()
    if a.addr not in funcs:
        die("that address is not in functions.csv")
    draft = attempts_dir() / f"{a.addr:x}.cpp"
    if not draft.is_file():
        die(f"no saved draft attempts/{a.addr:x}.cpp; run 'save ADDR' first")
    try:
        game = load_game()
    except SystemExit:
        game = None
    with symbol_warnings(False):
        r = check_file(draft, funcs, game)
    info = equiv_info(a.addr, funcs, r, checked=True)
    print(equiv_line(info) if info else "no equivalent record yet")
    if game is None and not info:
        print("unwind data not checked: no game was used")
    print(f"draft: attempts/{draft.name}  {r.status}  {r.summary or r.detail}")
    text = draft.read_text("utf-8-sig")
    print(f"draft-sha256: {text_hash(text)}")
    print(f"inputs-sha256: {inputs_hash(text)}")
    print(f"result-sha256: {r.compiled_hash or '(did not compile)'}")
    if r.hint:
        print("HINT: " + r.hint)
    for problem in clean_draft_problems(text):
        print(problem)
    return 0 if not info or info["valid"] else 1


def cmd_status(a):
    funcs = functions()
    listed = {va: r for va, r in funcs.items() if r["kind"] == "game"}
    files = {int(p.stem, 16) for p in solved_files()} & set(listed)
    eq = equiv_all(funcs)
    print(f"{len(files)} of {len(listed)} game functions have a file in src/game (verify checks exact matches)")
    print(f"equivalent (not counted as matches): {len(eq['confirmed'])} confirmed, {len(eq['candidates'])} candidate")
    for info in eq["confirmed"]:
        print(f"  confirmed: 0x{info['address']:x} {info['fields'].get('function', '')} (attempts/{info['address']:x}.equiv)")
    for info in eq["candidates"]:
        print(f"  candidate: 0x{info['address']:x} {info['fields'].get('function', '')} (attempts/{info['address']:x}.equiv)")
    for info in eq["invalid"].values():
        print(f"  invalid: 0x{info['address']:x} (attempts/{info['address']:x}.equiv): " + "; ".join(info["problems"]))
    for addr in eq["solved"]:
        print(f"  delete: 0x{addr:x} is solved; delete attempts/{addr:x}.equiv")
    return 0


def cmd_class(a):
    classes = {}  # lower case name: (name, its functions)
    for va, r in sorted(functions().items()):
        cls, colons, _ = (r["name"] or "").partition("::")
        if colons:
            classes.setdefault(cls.lower(), (cls, []))[1].append((va, r))
    want = a.name.lower()
    if want not in classes:
        similar = [classes[c][0] for c in difflib.get_close_matches(want, classes, n=5, cutoff=0.4)]
        die(f"no class '{a.name}' in functions.csv" + ("\nsimilar: " + ", ".join(similar) if similar else ""))
    every = classes[want][1]
    rows = [(va, r) for va, r in every if r["kind"] == "game"]
    done = {int(p.stem, 16) for p in solved_files()}
    for va, r in rows:
        mark = "file" if va in done else "no file"
        print(f"0x{va:x}  {r['size']:>5} bytes  {mark:7}  {r['name']}")
    have = sum(va in done for va, _ in rows)
    left = len(every) - len(rows)
    print(f"\n{len(rows)} functions, {have} have a file (verify says which match)"
          + (f"; {left} generated ones left out" if left else ""))


def cmd_field(a):
    fields, blank = [], []
    for p in sorted((SRC / "include" / "types").glob("*.h")):
        text = p.read_text("utf-8-sig")
        # shortcut: only a field that starts there; finding a member inside one (a TArray's Num) needs field sizes.
        fields += [f"{p.stem}  {m[1]}  {m[2].rstrip(', ')}".rstrip()
                   for m in re.finditer(r"^ +(?!uint8 unknown_)([^;\n]+;) *// *(.*?)0x([0-9a-f]+) *$", text, re.M)
                   if int(m[3], 16) == a.offset]
        if any(0 <= a.offset - int(start, 16) < int(size, 16)
               for start, size in re.findall(r"unknown_([0-9a-f]+)\[0x([0-9a-f]+)\]", text)):
            blank.append(p.stem)
    print("\n".join(fields) or f"no known field starts at 0x{a.offset:x}")
    if blank:
        print("only unknown_ bytes there: " + (", ".join(blank) if len(blank) <= 8 else f"{len(blank)} classes"))


# ---------------------------------------------------------------- code quality (advice only, never a failure)

# Names that only say where something is, not what it is.
OPEN_NAME = re.compile(
    r"\b(?:[Uu]nknown_\w+|\w*RenameMe\w*|FElem\d+|some[A-Z]\w*"
    r"|\w+_14[0-9a-f]{7}"                                       # after an address
    r"|[a-z]\w*?_(?=[a-f]*\d)[0-9a-f]{3}"                       # loadFlag_0a8
    r"|(?:[Ff]lag|[Ff]ield|[Bb]yte|[Dd]?[Ww]ord|[Qq]word|unk|var)_?(?=[a-fA-F]*\d)[0-9a-fA-F]{2,4})\b")
QUALITY = [
    ("raw offset", re.compile(
        r"\(\s*(?:const\s+)?(?:u?int8|char|BYTE)\s*\*\s*\)\s*[\w.>-]+\s*[+-]\s*(?:0x[0-9a-fA-F]+|\d+)"
        r"|\(\s*(?:const\s+)?\w+\s*\*+\s*\)\s*\(\s*(?:\(\s*\w+\s*\)\s*)?[\w.>-]+\s*[+-]\s*0x[0-9a-fA-F]+\s*\)")),
    ("type pun", re.compile(r"\*\s*\(\s*(?:const\s+)?\w+\s*\*+\s*\)\s*&\s*[\w.>-]+")),
]
# Code that is usually only there for the compiler ('What counts as a trick' in AGENTS.md). Matched over the whole file.
TRICKS = [
    ("volatile", re.compile(r"\bvolatile\b")),
    ("alias hint", re.compile(r"\b__restrict\b|\b__declspec\s*\(\s*(?:noalias|restrict)\s*\)")),
    ("struct around one pointer", re.compile(r"\bstruct\s+\w+\s*\{\s*(?:const\s+)?[\w:<>]+\s*\*+\s*\w+\s*;\s*\}")),
    ("wrapped to stop reordering", re.compile(r"\[[&=]?\]\s*(?:\(\s*\)\s*)?\{[^{}]*\}\s*\(\s*\)")),
    ("does nothing", re.compile(
        r"\(\s*void\s*\)\s*[A-Za-z_]\w*\s*;"
        r"|(?<![\w.>\]):*-])\b([A-Za-z_]\w*(?:(?:\.|->)\w+)*)\s*=\s*\1\s*;"
        r"|\bdo\s*\{\s*\}\s*while\s*\(\s*(?:0|false)\s*\)")),
]
PROTOTYPE = re.compile(r'^(?:extern\s+""\s+)?(?:__declspec\(\w+\)\s+)?(?!return\b)[A-Za-z_][\w:<>]*[\w:<>\s*&]*?'
                       r"\b(\w+)\(([^;{}()]*)\);", re.M)


def signature(params):
    """The parameter types of a prototype. The return type is left out: callers may name the class they get back."""
    types = [re.sub(r"(?<=[\w>*&\s])\b[A-Za-z_]\w*$", "", p.strip()) for p in params.split(",")]
    return tuple(re.sub(r"\b(class|struct)\b|\s", "", t) for t in types)


def quality_findings(src):
    """[(path, line, kind, text)] for the solved files and class headers under src, and tricks in saved attempts."""
    code = {}
    for f in (sorted(src.glob("game/*.cpp")) + sorted(src.glob("include/types/*.h"))
              + sorted(src.parent.glob("attempts/*.cpp"))):
        text = f.read_text("utf-8-sig", errors="replace")
        # Comments and strings are blanked, but their line breaks stay so that line numbers hold.
        code[f.relative_to(src.parent).as_posix()] = TOKEN.sub(
            lambda m: " " + "\n" * m[0].count("\n") if m["comment"] else '""' if m["text"] else m[0], text)
    # A 'some...' field in a class header is the game's own name, not a placeholder of ours.
    real = {n for path, text in code.items() if path.endswith(".h")
            for n in re.findall(r"\b(some[A-Z]\w*)\s*[;\[]", text)}
    out, declared = [], {}
    for path, text in code.items():
        out += [(path, text.count("\n", 0, m.start()) + 1, kind, " ".join(m[0].split()))
                for kind, pattern in TRICKS for m in pattern.finditer(text)]
        if path.startswith("attempts/"):
            continue  # unfinished names and casts are expected there
        seen = set()
        for number, line in enumerate(text.split("\n"), 1):
            if line.lstrip().startswith("static_assert"):
                continue
            line = re.sub(r"\buint8\s+unknown_\w+\s*\[\w+\]", "", line)  # bytes nobody has named are fine
            for m in OPEN_NAME.finditer(line):
                if m[0] not in seen and m[0] not in real:
                    seen.add(m[0])
                    out.append((path, number, "open name", m[0]))
            out += [(path, number, kind, m[0]) for kind, pattern in QUALITY for m in pattern.finditer(line)]
        for m in PROTOTYPE.finditer(text):
            declared.setdefault(m[1], []).append((signature(m[2]), path, text.count("\n", 0, m.start()) + 1))
    for name, places in declared.items():
        kinds = [p[0] for p in places]
        most = max(map(kinds.count, kinds))
        usual = {k for k in kinds if kinds.count(k) == most}
        if len(set(kinds)) > 1:
            out += [(path, number, "declared two ways", name) for kind, path, number in places
                    if len(usual) > 1 or kind not in usual]
    return sorted(out)


def cmd_quality(a):
    found = quality_findings(SRC)
    if a.addr is not None:
        path = f"src/game/{a.addr:x}.cpp"
        if not (SRC.parent / path).is_file():
            path = f"attempts/{a.addr:x}.cpp"
        if not (SRC.parent / path).is_file():
            die(f"no src/game or attempts file for 0x{a.addr:x}")
        found = [f for f in found if f[0] == path]
    totals = {}
    for path, number, kind, text in found:
        totals[kind] = totals.get(kind, 0) + 1
        print(f"{path}:{number}: {kind}: {text}")
    summary = ", ".join(f"{n} {kind}" for kind, n in sorted(totals.items()))
    print(f"{len(found)} warnings in {len({f[0] for f in found})} files" + (f" ({summary})" if summary else "")
          + ". Advice only: see 'Code quality' in AGENTS.md")


def main():
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(encoding="utf-8", errors="replace")
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    addr = {"type": lambda s: int(s, 16)}
    s = sub.add_parser("setup"); s.add_argument("--exe"); s.set_defaults(fn=cmd_setup)
    s = sub.add_parser("next"); s.set_defaults(fn=cmd_next)
    s.add_argument("--count", type=int, default=8)
    s.add_argument("--closest", action="store_true", help="saved attempts with the fewest instructions left")
    s.add_argument("--include-equivalent", action="store_true", help="also offer confirmed equivalent functions")
    s.add_argument("--min", type=int, default=0); s.add_argument("--max", type=int, default=1 << 30)
    s = sub.add_parser("show"); s.add_argument("addr", nargs="+", **addr)
    s.add_argument("--callers", action="store_true"); s.set_defaults(fn=cmd_show)
    s = sub.add_parser("new"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_new)
    s = sub.add_parser("check"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_check)
    s.add_argument("--full", action="store_true", help="also print the full GAME/YOURS diff")
    s = sub.add_parser("save"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_save)
    s = sub.add_parser("equiv"); s.add_argument("addr", **addr); s.set_defaults(fn=cmd_equiv)
    s = sub.add_parser("status"); s.set_defaults(fn=cmd_status)
    s = sub.add_parser("verify"); s.add_argument("--ci", action="store_true"); s.set_defaults(fn=cmd_verify)
    s = sub.add_parser("class"); s.add_argument("name"); s.set_defaults(fn=cmd_class)
    s = sub.add_parser("quality"); s.add_argument("addr", nargs="?", **addr); s.set_defaults(fn=cmd_quality)
    s = sub.add_parser("field"); s.add_argument("offset", **addr); s.set_defaults(fn=cmd_field)
    a = p.parse_args()
    return a.fn(a) or 0


if __name__ == "__main__":
    sys.exit(main())
