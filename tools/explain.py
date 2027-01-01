"""Advisory alignment only. Never feed these pairs back into the checker."""
import difflib
import re
import struct
import subprocess
import tempfile
from collections import Counter, namedtuple
from pathlib import Path

import dds
from tools.permute import REGISTER, STACK, width


Row = namedtuple("Row", "off text ref edge", defaults=(None, None))


def source_lines(data, filename, symbol, code):
    """A second compile keeps listing options out of the object used for the verdict."""
    with tempfile.TemporaryDirectory() as tmp:
        src, obj, listing = (Path(tmp) / s for s in (filename, "hint.obj", "hint.cod"))
        src.write_bytes(data)
        ok, _ = dds.compile_file(src, obj, "/FAcs", f"/Fa{listing}")
        if not ok or not listing.exists():
            return {}
        check = dds.Obj(obj)
        if not any(n == symbol and sec > 0 and check.data(sec)[start:] == code
                   for n, start, sec, _, _ in check.syms.values()):
            return {}
        lines = listing.read_text("utf-8", errors="replace").splitlines()
    result, active, local, line = {}, False, False, None
    for s in lines:
        if s.startswith("; File "):
            local, line = Path(s[7:]).name == filename, None
        elif s.startswith(symbol + " PROC"):
            active = True
        elif active and s.startswith(symbol + " ENDP"):
            break
        elif active and local:
            if m := re.match(r"; (\d+)\s+:", s):
                line = int(m[1])
            elif line and (m := re.match(r"  ([0-9a-f]{5,})\s", s)):
                result[int(m[1], 16)] = line
    return result


def references(obj, code, hit, va, uses):
    """Read the original addends, before compare substitutes same-offset game addresses."""
    _, start, section, _, _ = hit
    refs = {}
    for pos, sym, kind in obj.secs[section - 1][3]:
        if kind == 3 or pos < start:
            continue
        off = pos - start
        name, value, sec, _, _ = obj.syms[sym]
        addend = struct.unpack_from("<i", code, off)[0]
        if sec == section:
            refs[off] = va + value - start + addend
        elif sec > 0 and name.startswith(dds.CONSTANTS):
            refs[off] = obj.data(sec)[value + addend:]
        else:
            target = uses.get(name, uses.get(dds.plain(name), dds.RUNTIME.get(name)))
            refs[off] = target + addend if target is not None else dds.plain(name)
    return refs


def rows(code, va, refs):
    result = []
    for ins in dds.disasm(code, va):
        off, op, args = ins.address - va, ins.mnemonic, ins.op_str
        ref = edge = None
        if "[rip" in args:
            ref = refs.get(off + ins.disp_offset, "?")
            args = re.sub(r"\[rip[^]]*\]", "[rip]", args)
        elif (op == "call" or op.startswith("j")) and args.startswith("0x"):
            ref = refs.get(off + ins.imm_offset)
            if ref is None and op == "call":
                ref = int(args, 16)
            elif ref is None:
                edge = int(args, 16) - va
            args = ""
        result.append(Row(off, (op + " " + args).strip(), ref, edge))
    return result


def alignment(a, b):
    """Anchor on direct call destinations in order, then pair operations within each interval."""
    def calls(seq):
        return [i for i, r in enumerate(seq) if r.text == "call" and r.ref is not None]

    def shape(r):
        return REGISTER.sub(lambda m: f"R{width(m[0])}", STACK.sub("[slot]", r.text))

    ca, cb = calls(a), calls(b)
    match = difflib.SequenceMatcher(None, [a[i].ref for i in ca], [b[j].ref for j in cb], autojunk=False)
    anchors = [(ca[i + k], cb[j + k]) for i, j, n in match.get_matching_blocks() for k in range(n)]
    pairs = {}
    x = y = 0
    for i, j in [*anchors, (len(a), len(b))]:
        # Preserve exact runs before masking registers, or a moved store can look like a slot swap.
        run = difflib.SequenceMatcher(None, [r.text for r in a[x:i]], [r.text for r in b[y:j]], autojunk=False)
        for tag, u, end, v, stop in run.get_opcodes():
            left, right = x + u, y + v
            if tag == "equal":
                pairs.update(zip(range(left, x + end), range(right, y + stop)))
            elif tag == "replace":
                loose = difflib.SequenceMatcher(None, list(map(shape, a[left:x + end])),
                                                list(map(shape, b[right:y + stop])), autojunk=False)
                for p, q, n in loose.get_matching_blocks():
                    pairs.update((left + p + k, right + q + k) for k in range(n))
        if i < len(a):
            pairs[i] = j
        x, y = i + 1, j + 1
    return {i: j for i, j in pairs.items() if a[i].text != "call" or a[i].ref == b[j].ref}


def report(a, b, lines, names, read):
    pairs = alignment(a, b)
    offsets = {a[i].off: b[j].off for i, j in pairs.items()}
    used = set(pairs.values())
    counts, examples, regs = Counter(), {}, Counter()

    def at(r):
        return f"+{r.off:x}" + (f" (~line {lines[r.off]})" if r.off in lines else "")

    def label(ref):
        if isinstance(ref, bytes):
            return "object constant"
        return f"{names.get(ref, '')} 0x{ref:x}".strip() if isinstance(ref, int) else str(ref)

    def note(kind, example):
        counts[kind] += 1
        examples.setdefault(kind, example)

    for i, j in pairs.items():
        g, o = a[i], b[j]
        where = f"GAME +{g.off:x}, YOURS {at(o)}"
        if g.edge is not None or o.edge is not None:
            if g.edge not in offsets or offsets[g.edge] != o.edge:
                note("check edge", f"{where}: {g.text} destinations do not pair")
            elif g.edge != o.edge:
                counts["jumps to paired destinations"] += 1
        elif g.ref is not None or o.ref is not None:
            if isinstance(o.ref, bytes):
                if not o.ref or not isinstance(g.ref, int) or read(g.ref, len(o.ref)) != o.ref:
                    note("check constant", where)
            elif g.ref != o.ref:
                note("check reference", f"{where}: {label(g.ref)} vs {label(o.ref)}")
            if g.off != o.off and g.text == "call":
                note("shifted calls", f"{label(o.ref)}: {where}")
        if g.text != o.text:
            if re.sub(r"\[(\w+) \+ (\w+)(?= |\])", r"[\2 + \1", g.text) == o.text:
                note("address operand swaps", where)
                continue
            if STACK.findall(g.text) != STACK.findall(o.text):
                note("stack", f"{where}: {g.text} vs {o.text}")
            for x, y in zip(REGISTER.findall(STACK.sub("", g.text)), REGISTER.findall(STACK.sub("", o.text))):
                if x != y:
                    regs[y, x] += 1
                    examples.setdefault((y, x), where)

    # A store moved past another operation often looks like one deletion and one insertion.
    extra = {j: r for j, r in enumerate(b) if j not in used}
    by_text = {}
    for j, r in reversed(extra.items()):
        if r.ref is None and r.edge is None and not r.text.startswith("nop"):
            by_text.setdefault(r.text, []).append(j)
    for i, r in enumerate(a):
        if i in pairs:
            continue
        if r.text == "call" and r.ref is not None:
            note("unpaired GAME calls", f"{label(r.ref)} at +{r.off:x}")
        elif r.ref is None and r.edge is None and by_text.get(r.text):
            other = extra.pop(by_text[r.text].pop())
            note("possible moves", f"{r.text}: GAME +{r.off:x}, YOURS {at(other)}")
        else:
            note("other GAME", f"+{r.off:x} {r.text}")
    for r in extra.values():
        if r.text == "call" and r.ref is not None:
            note("unpaired YOURS calls", f"{label(r.ref)} at {at(r)}")
        else:
            note("other YOURS", f"{at(r)} {r.text}")
    out = ["Hints only: pairing and source lines are estimates; repeated calls can be ambiguous."]
    if counts["shifted calls"] and not (counts["unpaired GAME calls"] or counts["unpaired YOURS calls"]):
        out.append("  Direct call targets agree in order. Same-offset warnings may compare different calls.")
    calls = ("unpaired GAME calls", "unpaired YOURS calls")
    out += [f"  {counts[k]} {k}: {examples[k]}"
            for k in sorted((k for k in counts if k in examples), key=lambda k: k not in calls)]
    if regs:
        top = regs.most_common(3)
        mapping = ", ".join(f"{y}->{x} ({n})" for (y, x), n in top)
        out.append(f"  Registers YOURS->GAME: {mapping}; first use of top pair: {examples[top[0][0]]}")
    if n := counts["jumps to paired destinations"]:
        out.append(f"  {n} jumps to paired destinations changed offset.")
    return out if len(out) > 1 else []


def hints(game, funcs, va, want, fields, obj, hit, uses, data, filename):
    symbol, start, sec, _, _ = hit
    code = obj.data(sec)[start:]
    try:
        lines = source_lines(data, filename, symbol, code)
    except (OSError, subprocess.TimeoutExpired):
        lines = {}
    names = {t: dds.plain(n) for n, t in {**dds.RUNTIME, **uses}.items()}
    for t in fields.values():
        if t in funcs and funcs[t]["name"]:
            names[t] = funcs[t]["name"]
    end = min(dds.jump_table_entries(want, va), default=len(want))
    ours = len(code)
    entries = {p - start for p, _, kind in obj.secs[sec - 1][3] if kind == 3}
    while ours - 4 in entries:
        ours -= 4
    return report(rows(want[:end], va, fields), rows(code[:ours], va, references(obj, code, hit, va, uses)),
                  lines, names, game.read)
