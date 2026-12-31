"""Compares a file with the game when it also defines other functions of the game.

Run it in the project folder, after `python dds.py setup`:

    python PATH/measure.py            every file of this package
    python PATH/measure.py FILE ...   only these files

A file names what it defines in its first lines:
    // name: NAME, // address: 0x...   the function it is about, as usual
    // body: NAME = 0x...              another function of the game that it defines
    // uses: NAME = 0x...              everything it only declares, as usual
Each function is compared on its own, with its call targets.
"""
import difflib
import re
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
try:
    import dds
except ImportError:
    sys.exit("Run this in the project folder, where dds.py is.")

FUNCS, GAME = dds.functions(), dds.load_game()


def size_of(va):
    row = FUNCS.get(va) or dds.outside(GAME, FUNCS, va) or dds.die(f"no function known at 0x{va:x}")
    return int(row["size"])


def plain_lines(code, va, jump_targets):
    lines = [re.sub(r"^\s*\+\w+\s+", "", x) for x in dds.show_lines(GAME, FUNCS, code, va)]
    lines = [re.sub(r"\s*;.*", "", x) for x in lines]
    return lines if jump_targets else [re.sub(r"^(j\w+\s+)\+\w+", r"\1L", x) for x in lines]


def same_lines(a, b):
    return sum(m.size for m in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks())


def compare(obj, name, va, known):
    hits = [s for s in obj.syms.values() if s[2] > 0 and s[3] == 0x20 and name in (s[0], dds.plain(s[0]))]
    if len(hits) != 1:
        return False, f"{len(hits)} functions in the file have this name"
    _, start, section, _, _ = hits[0]
    code = bytearray(obj.data(section)[start:])
    size, problems = size_of(va), set()
    want = GAME.read(va, size)
    fields = dds.address_fields(want, va)
    for off, sym, typ in obj.secs[section - 1][3]:
        off -= start
        if not 0 <= off <= len(code) - 4:
            continue
        label = obj.syms[sym][0]
        target = next((known[k] for k in (label, dds.plain(label)) if k in known), None)
        if target is None:
            problems.add(f"{dds.plain(label)} has no address")
            continue
        target += struct.unpack_from("<i", code, off)[0]
        struct.pack_into("<i", code, off, target - (va + off + typ))
        if len(code) == size and fields.get(off) != target:
            problems.add(f"+{off:x} {dds.plain(label)}: the game goes somewhere else")
    if bytes(code) == want and not problems:
        return True, "MATCH"
    scores = []
    for jump_targets in (True, False):
        a, b = plain_lines(want, va, jump_targets), plain_lines(bytes(code), va, jump_targets)
        scores.append(same_lines(a, b))
    right = sum(x == y for x, y in zip(code, want))
    return False, "; ".join([f"DIFFERENT, {len(code)} bytes, the game has {size}, {right} in the right place; "
                             f"{scores[0]} of {len(a)} instructions match, {scores[1]} without jump targets",
                             *sorted(problems)])


def measure(path):
    text = path.read_text("utf-8")
    header = lambda word: {n: int(a, 16) for n, a in re.findall(rf"^// {word}: (\S+) = (0x\w+)$", text, re.M)}
    main = {re.search(r"^// name: (\S+)$", text, re.M)[1]: int(re.search(r"^// address: (0x\w+)$", text, re.M)[1], 16)}
    bodies = header("body")
    known = {**header("uses"), **main, **bodies, **dds.RUNTIME}
    print(path.name)
    refused = dds.lint(text)
    if refused:
        print("  refused by the project's rules: " + "; ".join(refused))
    with tempfile.TemporaryDirectory() as tmp:
        ok, out = dds.compile_file(path, Path(tmp) / "a.obj")
        if not ok:
            print("  DOES NOT COMPILE\n" + out)
            return
        obj = dds.Obj(Path(tmp) / "a.obj")
    for name, va in {**main, **bodies}.items():
        print(f"  0x{va:x} {name}: {compare(obj, name, va, known)[1]}")


if __name__ == "__main__":
    here = Path(__file__).resolve().parent
    for file in map(Path, sys.argv[1:]) if sys.argv[1:] else sorted(here.glob("*.cpp")) + sorted(here.glob("bodies/*.cpp")):
        measure(file)
