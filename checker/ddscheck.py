#!/usr/bin/env python3
"""
ddscheck - DDS1 function-match checker (DDS standards 2026-12-14.1, adopting
f4decomp standards 2026-12-14.2 Q1-Q14; see checker/STANDARDS.md).
Image gate -> standards lint -> (external compile) -> aligned diff.
Tracker commands here share the CSV schema of checker/tracker.py.

Usage:
  python ddscheck.py --check-image <inventory.json> <exePath> <pakPath>
  python ddscheck.py lint <file.cpp> [--tracker functions.csv]
  python ddscheck.py compare <orig.bin> <cand.bin> [--addr 0x140000000]
Exit codes: 0 ok/warnings, 1 refused/mismatch, 2 usage/io error.
"""
import csv, hashlib, json, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
STATUSES = ["unidentified", "identified", "decompiled", "reconstructed", "verified"]

# --- standards lint (rule, kind, pattern, fix) ------------------------------
# kind: R=refuse, F=flag(debt). Line-based specials (volatile Q1/Q14, Q5 types,
# Q10 comments) handled in lint() below.
CODE_RULES = [
    ("Q1", "R", r"_ReadWriteBarrier\s*\(", "remove codegen steering; write plain code"),
    ("Q1", "R", r"#\s*pragma\s+(optimize|intrinsic|function)\b", "no #pragma optimize/intrinsic/function"),
    ("Q1", "R", r"__pragma\s*\(", "no __pragma steering"),
    ("Q1", "R", r"__declspec\s*\(\s*noinline\s*\)", "no invented noinline helpers"),
    ("Q1/Q2", "R", r"\?\?[=/()!<>-]", "no trigraphs"),
    ("Q2", "R", r"\b(__asm|_asm)\b", "no inline assembly; use intrinsic/plain C++"),
    ("Q3", "R", r"\bundefined\d+\b", "use real types, name every local/param"),
    ("Q3", "R", r"\bCONCAT\d+\b|\bSUB\d+\b|\bZEXT\d*\b", "replace decompiler macros with real code"),
    ("Q3", "R", r"\bparam_\d+\b", "give parameters real names"),
    ("Q3", "R", r"\b[ui]Var\d+\b|\bpVar\d+\b", "give variables real names"),
    ("Q3", "R", r"\blocal_[0-9a-fA-F]+\b", "rename decompiler stack slot (local_face is fine)"),
    ("Q3", "R", r"\bin_(EAX|EBX|ECX|EDX|ESI|EDI|RAX|RBX|RCX|RDX|RSI|RDI|R8|R9)\b", "rename decompiler register arg"),
    ("Q3", "F", r"\b(argument|value)\d+\b", "Geiger-1 shape debt: real names + named fields"),
    ("Q4", "R", r"\*\s*\([^)]*\)\s*\(\s*(?:char|uint8_t|void)\s*\*\)\s*this\s*\+", "access the named field, not *(T*)((char*)this+off)"),
    ("Q4", "F", r"\(\s*(?:char|uint8_t|void)\s*\*\)\s*\w+\s*\+\s*0x", "raw offset on unknown field: add field to shared header (Q4 debt)"),
    ("Q5", "R", r"\b(unsigned\s+char|uint8_t|char)\s+(pad|padding|filler|_pad)\d*\s*\[", "filler array: declare named fields at real offsets"),
    ("Q9", "F", r"\bFUN_[0-9a-fA-F]+\b", "placeholder name: give real name + // src: provenance"),
    ("Q14", "F", r"\(\s*\(", "redundant-paren shaping: remove if still verifies (declare // Q14: if needed)"),
    ("Q14", "F", r"\(\s*\((?:float|double|int32|uint8|bool|int|uint32)\)", "redundant cast shaping"),
    ("GEN", "R", r"\b0x14[0-9a-fA-F]{7,}\b", "hard-coded absolute address in code (provenance comments exempt)"),
]
COMMENT_RULES = [  # Q10, scanned on comment text only
    ("Q10", "R", r"[\w.+-]+@[\w-]+\.[\w.]+", "no e-mail addresses in comments"),
    ("Q10", "R", r"[A-Za-z]:\\", "no absolute/internal paths in comments"),
    ("Q10", "R", r"/(?:Users|home)/[^\s\"']+", "no absolute/internal paths in comments"),
    ("Q10", "R", r"\b(claude|chatgpt|copilot|gpt-\d|opus\s*\d+\b|muse\s+spark)", "no model/tool names in comments"),
    ("Q10", "R", r"\bchk_[0-9a-fA-F]{4,}\b", "no checkpoint ids in comments"),
    ("Q10", "R", r"\b7656119\d{10}\b", "no Steam ids in comments"),
]
ALLOWED_SRC = ("reflection", "rtti", "ue4", "dds2", "community", "modding", "reasoned", "ghidra", "string")

def split_comments(src):
    """Return (code_with_comments_blanked, [(lineno, comment_text)])."""
    comments = []
    def grab(m):
        start_line = src.count("\n", 0, m.start()) + 1
        comments.append((start_line, m.group(0)))
        return " " * len(m.group(0))
    code = re.sub(r"/\*.*?\*/", grab, src, flags=re.S)
    out = []
    for i, ln in enumerate(code.splitlines(), 1):
        j = ln.find("//")
        if j >= 0:
            comments.append((i, ln[j:]))
            out.append(ln[:j])
        else:
            out.append(ln)
    return "\n".join(out), comments

def load_exceptions():
    p = HERE / "exceptions.json"
    try:
        data = json.loads(p.read_text(encoding="utf-8-sig"))
        return data.get("exceptions", [])
    except Exception:
        return []

def load_shared_types():
    p = HERE / "shared_types.txt"
    if not p.exists(): return set()
    return {ln.strip() for ln in p.read_text(encoding="utf-8-sig").splitlines()
            if ln.strip() and not ln.strip().startswith("#")}

def lint(path, tracker=None):
    src = Path(path).read_text(errors="replace")
    code, comments = split_comments(src)
    code_lines = code.splitlines()
    src_lines = src.splitlines()
    exceptions = load_exceptions()
    errors, warnings = [], []

    def emit(kind, rule, line, why, text):
        for ex in exceptions:
            if ex.get("rule") == rule and ex.get("contains", "") in text:
                return  # suppressed by recorded exception
        msg = f"{'REFUSED' if kind == 'R' else 'FLAGGED'} [{rule}] {path}:{line}: {why} [{text.strip()[:80]}]"
        (errors if kind == "R" else warnings).append(msg)

    for rule, kind, pat, fix in CODE_RULES:
        for m in re.finditer(pat, code):
            line = code.count("\n", 0, m.start()) + 1
            emit(kind, rule, line, fix, m.group(0))
    # Q1 volatile locals (line-based; Q14 exceptions for cited/declared)
    for i, ln in enumerate(code_lines, 1):
        if re.search(r"\bvolatile\b", ln):
            whole = src_lines[i - 1] if i - 1 < len(src_lines) else ""
            prev = src_lines[i - 2] if i >= 2 else ""
            cited = re.search(r"[\w.]+\.(h|hpp|cpp):\d+", whole + " " + prev)
            declared = "// Q14:" in whole
            if cited or declared:
                emit("F", "Q14", i, "volatile from library declaration (cited/declared Q14 debt)", ln.strip())
            else:
                emit("R", "Q1", i, "no volatile locals (cite library file:line + // Q14: to count as Q14 debt)", ln.strip())
        # backslash continuation outside preprocessor lines
        if ln.rstrip().endswith("\\") and not ln.lstrip().startswith("#"):
            emit("R", "Q1", i, "no backslash line continuations", ln.strip())
    # Q5 shared types
    shared = load_shared_types()
    for m in re.finditer(r"\b(?:struct|class)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{", code):
        line = code.count("\n", 0, m.start()) + 1
        if m.group(1) in shared:
            emit("R", "Q5", line, f"type {m.group(1)} is shared: include its header, do not redefine", m.group(0))
        else:
            emit("F", "Q5", line, f"private type {m.group(1)} not in shared headers yet (debt until promoted)", m.group(0))
    # Q10 comments
    for line, ctext in comments:
        for rule, kind, pat, fix in COMMENT_RULES:
            m = re.search(pat, ctext)
            if m: emit(kind, rule, line, fix, m.group(0))
    # Q9 provenance
    m = re.search(r"//\s*src:\s*([A-Za-z0-9_.-]+)", src)
    if not m:
        warnings.append(f"FLAGGED [Q9] {path}: no // src: provenance tag")
    elif not any(m.group(1).lower().startswith(a) for a in ALLOWED_SRC):
        warnings.append(f"FLAGGED [Q9] {path}: unrecognised provenance source '{m.group(1)}'")
    # Q6 tracker name binding
    if tracker and Path(tracker).exists():
        bound = {}
        with open(tracker, newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f):
                nm = row.get("name")
                if nm:
                    if nm in bound and bound[nm] != row.get("address"):
                        errors.append(f"REFUSED [Q6] {path}: tracker name {nm} bound to two addresses")
                    bound[nm] = row.get("address")
    return errors, warnings

# --- image gate -----------------------------------------------------------
def sha256_of(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()

def check_image(inv_path, exe_path, pak_path):
    inv = json.loads(Path(inv_path).read_text(encoding="utf-8-sig"))
    ok = True
    want_exe = inv.get("exe", {}).get("sha256", "").lower()
    got_exe = sha256_of(exe_path)
    print(f"exe sha256: got {got_exe}\n            want {want_exe}")
    if want_exe and got_exe != want_exe:
        print("IMAGE CHECK FAILED (exe hash)"); ok = False
    want_pak = inv.get("pak", {}).get("bytes")
    got_pak = Path(pak_path).stat().st_size
    print(f"pak bytes : got {got_pak} want {want_pak}")
    if want_pak is not None and got_pak != want_pak:
        print("IMAGE CHECK FAILED (pak size)"); ok = False
    bid = inv.get("appmanifest", {})
    print(f"buildid   : {bid.get('buildid')} (target {bid.get('TargetBuildID')})")
    print("IMAGE OK" if ok else "IMAGE CHECK FAILED")
    return 0 if ok else 1

# --- byte / disasm compare -------------------------------------------------
def compare(a_path, b_path, base=0x140000000):
    a = Path(a_path).read_bytes(); b = Path(b_path).read_bytes()
    if a == b:
        print(f"MATCH (exact bytes, {len(a)} bytes)"); return 0
    first = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
    print(f"bytes differ: len orig={len(a)} cand={len(b)} first_diff=0x{first:x} (VA 0x{base+first:x})")
    regs = [a[i:i+256] == b[i:i+256] for i in range(0, max(len(a), len(b)), 256)]
    print(f"region exactness (0x100 regions): {sum(regs)} of {len(regs)} exact")
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_64
    except ImportError:
        print("capstone not installed: instruction diff unavailable"); return 1
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    def norm(ins):
        op = re.sub(r"0x[0-9a-fA-F]+", "ADDR", ins.op_str)
        op = re.sub(r"\[(rip|rax|rbx|rcx|rdx|rsi|rdi|r8|r9|rsp|rbp)[^\]]*\]", "[MEM]", op)
        return f"{ins.mnemonic} {op}".strip()
    ia = [norm(i) for i in md.disasm(a, base)]
    ib = [norm(i) for i in md.disasm(b, base)]
    same = sum(1 for x, y in zip(ia, ib) if x == y)
    print(f"instructions: orig={len(ia)} cand={len(ib)} identical-in-order={same}")
    for i, (x, y) in enumerate(zip(ia, ib)):
        if x != y:
            print(f"first diff insn #{i}:\n  orig: {x}\n  cand: {y}"); break
    return 1

def main(argv):
    if len(argv) < 2:
        print(__doc__); return 2
    cmd = argv[1]
    if cmd == "--check-image":
        if len(argv) != 5: print("usage: ddscheck.py --check-image <inventory.json> <exe> <pak>"); return 2
        return check_image(argv[2], argv[3], argv[4])
    if cmd == "lint":
        tracker = argv[argv.index("--tracker") + 1] if "--tracker" in argv else None
        errs, warns = lint(argv[2], tracker)
        for w in warns: print(w)
        for e in errs: print(e)
        print("REFUSED BY THE STANDARDS" if errs else "LINT OK")
        return 1 if errs else 0
    if cmd == "compare":
        base = int(argv[argv.index("--addr") + 1], 0) if "--addr" in argv else 0x140000000
        return compare(argv[2], argv[3], base)
    print(f"unknown command: {cmd} (tracker lives in checker/tracker.py)"); return 2

if __name__ == "__main__":
    sys.exit(main(sys.argv))
