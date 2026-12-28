#!/usr/bin/env python3
"""Maintainers only: rebuild functions.csv from the game file.

Lists the functions in the part of the game file that holds the game's own module
(found from its script-function tables), with a fingerprint of each one. No code is stored.
"""
import bisect
import collections
import csv
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
import dds  # noqa: E402

# The game's own module inside the exe. Before it comes Unreal's WebM video plugin, after it
# Unreal's task system. From GLUE on, the code is what Unreal's build tool generated.
LO, HI, GLUE = 0x14045DDF0, 0x1404B39FF, 0x140499B80


def entries(game):
    """{start: end} for functions with unwind data; continuation pieces are joined or dropped."""
    rva, size = game.pdata
    raw = game.read(dds.BASE + rva, size)
    rows = [struct.unpack_from("<III", raw, i) for i in range(0, size - 11, 12)]
    out, dropped, root = {}, set(), {}
    for a, b, u in rows:
        a, b = a + dds.BASE, b + dds.BASE
        if not LO <= a <= HI:
            continue
        info = game.read(dds.BASE + u, 4)
        if (info[0] >> 3) & 4:  # chained: part of another function
            at = dds.BASE + u + 4 + 2 * ((info[2] + 1) & ~1)
            parent = struct.unpack("<I", game.read(at, 4))[0] + dds.BASE
            parent = root[a] = root.get(parent, parent)
            if out.get(parent) == a:
                out[parent] = b
            else:
                dropped.add(parent)
        else:
            out[a] = b
    return {a: b for a, b in out.items() if a not in dropped}, dropped


def leaves(game, funcs):
    """Small functions without unwind data, in the gaps between the others."""
    starts = sorted(funcs)
    for prev, nxt in zip(starts, starts[1:]):
        at, end = funcs[prev], nxt
        while at < end:
            code = game.read(at, end - at)
            pad = len(code) - len(code.lstrip(b"\xcc"))
            at += pad
            if at >= end:
                break
            if at % 16:
                break
            stop = far = 0
            for ins in dds.disasm(game.read(at, end - at), at):
                stop = ins.address + ins.size
                nextb = game.read(stop, 1) if stop < end else b"\xcc"
                # a branch that stays in this gap: the function goes on at least that far
                if ins.mnemonic[0] == "j" and ins.mnemonic != "jmp" and at < ins.operands[0].imm < end:
                    far = max(far, ins.operands[0].imm)
                if ins.mnemonic == "int3" and ins.address >= far:  # padding after a jump table
                    stop = at + len(game.read(at, ins.address - at).rstrip(b"\xcc"))
                    break
                if ins.mnemonic in ("ret", "jmp") and (nextb == b"\xcc" or stop % 16 == 0) and stop > far:
                    break
            else:
                break
            yield at, stop
            at = stop


def script_tables(game):
    """The game's own tables of script-callable functions: ({function: name}, [(table, [functions])])."""
    names, tables = collections.defaultdict(set), []
    text = game.secs[0]
    data_lo = dds.BASE + text[1] + text[2]

    def name_at(v):
        if not data_lo <= v < dds.BASE + 0x3300000:
            return None
        m = re.match(rb"[A-Za-z_]\w{2,}\0", game.read(v, 96) or b"")
        return m and m[0][:-1].decode()

    def is_code(v):
        return LO <= v <= HI

    for vsize, start, raw, off in game.secs[1:3]:
        words = struct.unpack_from(f"<{raw // 8}Q", game.d, off)
        i = 0
        while i < len(words) - 1:
            first = i
            if is_code(words[i]) and name_at(words[i + 1]):      # {builder, name}
                while i < len(words) - 1 and is_code(words[i]) and name_at(words[i + 1]):
                    names[words[i]].add("Z_Construct_" + name_at(words[i + 1]))
                    i += 2
            elif is_code(words[i + 1]) and name_at(words[i]):    # {name, function}
                while i < len(words) - 1 and is_code(words[i + 1]) and name_at(words[i]):
                    names[words[i + 1]].add("exec" + name_at(words[i]))
                    i += 2
                tables.append((dds.BASE + start + 8 * first, list(words[first + 1:i:2])))
            else:
                i += 1
    return {va: next(iter(n)) for va, n in names.items() if len(n) == 1}, tables


def class_names(game, funcs, tables):
    """{script function: class}, read from the code that registers each table under its class name."""
    refs = {va: address_targets(game, va, end) for va, end in funcs.items()}

    def wide(v):
        raw = game.read(v, 128) or b""
        m = re.match(rb"(?:[\w/]\0){3,60}\0\0", raw)
        return m and m[0][:-2].decode("utf-16le")

    def own_class(va):
        texts = [t for t in map(wide, refs.get(va, [])) if t]
        if "/Script/DrugDealerSimulator" in texts:
            rest = [t for t in texts if "/" not in t and t not in ("Engine", "Game")]
            return rest[0] if len(set(rest)) == 1 else None
        return None

    # Tables of different classes sit back to back; a new one starts wherever code points at it.
    pointed = set().union(*refs.values())
    split = []
    for table, members in tables:
        for i, va in enumerate(members):
            if i == 0 or table + 16 * i in pointed:
                split.append((table + 16 * i, []))
            split[-1][1].append(va)

    out = {}
    for table, members in split:
        found = set()
        for va, targets in refs.items():
            if table in targets:
                found |= {own_class(va)} | {own_class(t) for t in targets}
        found.discard(None)
        if len(found) == 1:
            out.update(dict.fromkeys(members, found.pop()))
    return out


def address_targets(game, va, end):
    return list(dds.address_fields(game.read(va, end - va), va).values())


def implementations(game, funcs, names, classes):
    """The glue for a script function ends by calling the real one: use that to name it."""
    found = collections.defaultdict(set)
    for va, name in names.items():
        if not name.startswith("exec") or va not in funcs:
            continue
        code = game.read(va, funcs[va] - va)
        calls = [i.operands[0].imm for i in dds.disasm(code, va)
                 if i.mnemonic in ("call", "jmp") and i.imm_size == 4]
        calls = [c for c in calls if not va <= c < funcs[va]]
        if calls and LO <= calls[-1] < GLUE:
            found[calls[-1]].add((classes[va] + "::" if va in classes else "") + name[4:])
    return {va: next(iter(n)) for va, n in found.items() if len(n) == 1}

def main():
    game = dds.load_game()
    funcs, dropped = entries(game)
    funcs.update(dict(leaves(game, funcs)))
    names, tables = script_tables(game)
    classes = class_names(game, funcs, tables)
    real = implementations(game, funcs, names, classes)
    names = {va: classes.get(va, '') + ('::' if va in classes else '') + n for va, n in names.items()}
    names.update(real)
    # The exe knows classes without Unreal's A/U prefix; the names of the class headers have it.
    prefixed = {p.stem[1:]: p.stem for p in (dds.SRC / "include" / "types").glob("*.h") if p.stem[0] in "AU"}
    for va, name in names.items():
        cls, sep, fn = name.partition("::")
        names[va] = prefixed.get(cls, cls) + sep + fn
    rows, skipped = [], 0
    for va, end in sorted(funcs.items()):
        code = game.read(va, end - va)
        insns = dds.disasm(code, va)
        jt = dds.jump_table_entries(code, va) if sum(i.size for i in insns) != len(code) else {}
        if sum(i.size for i in insns) != len(code) and not jt:
            skipped += 1        # holds data the checker can't compare, such as an unusual jump table
            continue
        h = dds.jump_table_hash(code, va, dds.address_fields(code, va), jt)
        rows.append([f"0x{va:x}", len(code), h, names.get(va, ""), "glue" if va >= GLUE else "game"])
    with open(dds.CSV, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(["address", "size", "sha256", "name", "kind"])
        w.writerows(rows)
    print(f"{len(rows)} functions, {sum(1 for r in rows if r[3])} named; "
          f"left out: {len(dropped)} split, {skipped} with jump tables")


if __name__ == "__main__":
    main()
