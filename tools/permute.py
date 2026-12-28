#!/usr/bin/env python3
"""Try small source rewrites of an attempt and keep what the checker scores better.

  python tools/permute.py 14046cfd0 140466800 --time 180
  python tools/permute.py --batch --time 120     every attempt, closest first; safe to leave running or stop

Reads src/game/<addr>.cpp or attempts/<addr>.cpp. Resumes from a better
.local/permute/<addr>.cpp and writes only there. Review the diff before use.
Targets the project's plain data types and built-in operators, not general C++.
"""
import argparse
import difflib
import hashlib
import os
import random
import re
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from itertools import islice
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import dds  # noqa: E402

LEX = re.compile(r"""//[^\n]*|/\*.*?\*/|^[ \t]*\#[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'"""
                 r"""|\.?\d(?:[eE][+-]|[\w.])*|[A-Za-z_]\w*|->|::|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||"""
                 r"""[-+*/%&|^]=|\S""", re.S | re.M)


class Node:
    def __init__(self, kind, i, j, kids=(), cond=None):
        self.kind, self.i, self.j, self.kids, self.cond = kind, i, j, list(kids), cond


class Source:
    """Tokens of a file and the statements of its function bodies."""

    def __init__(self, text):
        self.text = text
        found = [m for m in LEX.finditer(text) if not m[0].startswith(("//", "/*", "#")) and not m[0][:1].isspace()]
        self.t = [m[0] for m in found]
        # Only materialize fields declared as plain values in this file or its type headers.
        declarations = [text]
        for cls in re.findall(r'^#include "types/(\w+)\.h"', text, re.M):
            header = dds.SRC / "include" / "types" / f"{cls}.h"
            if header.is_file():
                declarations.append(header.read_text("utf-8"))
        self.plain = set(re.findall(rf"^\s*(?:{SCALAR}|FVector|\w+\*) (\w+);", "\n".join(declarations), re.M))
        self.pos = [(m.start(), m.end()) for m in found]
        self.pair, stack = {}, []
        for i, t in enumerate(self.t):
            if t in ("(", "[", "{"):
                stack.append(i)
            elif t in (")", "]", "}") and stack:
                o = stack.pop()
                self.pair[o], self.pair[i] = i, o
        self.bodies = []
        i = 0
        while i < len(self.t):
            if self.t[i] == "{" and i and self.t[i - 1] in (")", "const"):
                self.bodies.append(self.stmt(i))
            elif self.t[i] != "{" or (i > 1 and self.t[i - 2] == "namespace"):
                i += 1
                continue
            i = self.pair.get(i, i) + 1

    def stmt(self, i):
        t = self.t[i]
        if t == "{":
            end, kids, k = self.pair[i], [], i + 1
            while k < end:
                kids.append(self.stmt(k))
                k = kids[-1].j
            return Node("block", i, end + 1, kids)
        if t in ("if", "for", "while", "switch"):
            close = self.pair[i + 1]
            kids = [self.stmt(close + 1)]
            if t == "if" and kids[0].j < len(self.t) and self.t[kids[0].j] == "else":
                kids.append(self.stmt(kids[0].j + 1))
            return Node(t, i, kids[-1].j, kids, (i + 2, close))
        if t == "do":
            body = self.stmt(i + 1)
            return Node("do", i, self.pair[body.j + 1] + 2, [body])
        k = i
        while self.t[k] != ";":
            k = self.pair[k] + 1 if self.t[k] in ("(", "[", "{") else k + 1
        return Node("simple", i, k + 1)

    def src(self, i, j):
        """The text of tokens i..j-1."""
        return self.text[self.pos[i][0]:self.pos[j - 1][1]] if j > i else ""

    def span(self, i, j, new):
        return (self.pos[i][0], self.pos[j - 1][1], new)

    def fresh(self, word, suffix=""):
        """A readable name for a new local that the file does not use yet."""
        base = re.sub(r"^Get", "", word) or "value"
        base = base[0].lower() + base[1:] + suffix
        name, c = base, 2
        while name in self.t:
            name, c = f"{base}{c}", c + 1
        return name

    def remove(self, n):
        a, b, _ = self.span(n.i, n.j, "")
        start = self.text.rfind("\n", 0, a) + 1
        if not self.text[start:a].strip() and self.text[b:b+1] == "\n":
            return start, b+1, ""
        return a, b, ""


SCALAR = r"(?:u?int(?:8|16|32|64)?|bool|float|double|size_t)"
FIELD = r"\w+(?:(?:->|\.)\w+)+"
LITERAL = r"-?(?:\d+(?:\.\d+f?)?|true|false)"


def field_moves(s, body):
    """Reorder constant stores to distinct scalar fields of one generated class."""
    head = s.text[:s.pos[body.i][0]].rstrip().splitlines()[-1]
    for cls, ptr in re.findall(r"\b(\w+)\* (\w+)\b", head):
        header = dds.SRC / "include" / "types" / f"{cls}.h"
        if not header.is_file() or f'#include "types/{cls}.h"' not in s.text:
            continue
        layout = header.read_text("utf-8")
        if "union " in layout:
            continue
        fields = set(re.findall(rf"^    (?:{SCALAR}|(?:class )?\w+\*) (\w+);", layout, re.M))
        arrays = set(re.findall(r"^    TArray<\w+> (\w+);", layout, re.M))
        aliases, run = {}, []
        for n in body.kids:
            text = s.src(n.i, n.j)
            alias = re.fullmatch(rf"TArray<\w+>& (\w+) = {ptr}->(\w+);", text)
            if alias and alias[2] in arrays:
                aliases[alias[1]] = alias[2]
            direct = re.fullmatch(rf"{ptr}->(\w+) = {LITERAL};", text)
            member = re.fullmatch(rf"(\w+)\.(Data|Num|Max) = {LITERAL};", text)
            if direct and direct[1] in fields:
                field = direct[1]
            elif member and member[1] in aliases:
                field = aliases[member[1]] + "." + member[2]
            else:
                run.clear()
                if not alias:
                    aliases.clear()
                continue
            for other, earlier in reversed(run):
                if field == other:
                    break
                at = s.pos[earlier.i][0]
                yield "store", [(at, at, text + "\n    "), s.remove(n)]
            run.append((field, n))


def edits(s, block, unused=frozenset()):
    """Whole statement edits for the project's plain data types and built-in operators."""
    if block.kind != "block":
        for child in block.kids:
            nested = unused.difference(s.t[block.i:block.kids[0].i]) if block.kind == "if" else frozenset()
            yield from edits(s, child, nested)
        return
    for i, n in enumerate(block.kids):
        text = s.src(n.i, n.j)
        yield from edits(s, n, unused)
        # A previous use could have exposed the local through an alias.
        available = unused
        unused = unused.difference(s.t[n.i:n.j])
        decl = re.fullmatch(rf"{SCALAR} (\w+);", text)
        if decl:
            unused = unused.union([decl[1]])
        indent = " " * (s.pos[n.i][0] - s.text.rfind("\n", 0, s.pos[n.i][0]) - 1)
        if n.kind == "if" and len(n.kids) == 2:
            left, right = n.kids
            cond = s.src(*n.cond)
            if (left.kind == right.kind == "block" and not cond.startswith("!(")
                    and not re.search(r"(?<![=<>!])=(?!=)|[;{}]", cond)):
                yield "invert", [s.span(*n.cond, f"!({cond})"),
                                 s.span(left.i, left.j, s.src(right.i, right.j)),
                                 s.span(right.i, right.j, s.src(left.i, left.j))]
        if n.kind == "for":
            init = re.match(rf"for \(({SCALAR}) (\w+) = ({FIELD});", text)
            if init and init[2] not in re.split(r"->|\.", init[3]):
                name = s.fresh(init[2], "Start")
                new = text[:init.start(3)] + name + text[init.end(3):]
                yield "loop", [s.span(n.i, n.j, f"{init[1]} {name} = {init[3]};\n{indent}{new}")]
        if n.kind != "simple" or any(c in text for c in ('"', "'", "//", "/*")):
            continue

        # Give an existing scalar its own declaration without moving the evaluation.
        m = re.fullmatch(rf"({SCALAR}) (\w+) = ([^;{{}}]+);", text)
        if m and m[2] not in s.t[n.i+3:n.j] and "," not in re.sub(r"\([^()]*\)", "", text):
            yield "split", [s.span(n.i, n.j, f"{m[1]} {m[2]};\n{indent}{m[2]} = {m[3]};")]

        # Move only declarations with no initializer, or literal writes to an
        # unaliased scalar local. A use of the name is a hard boundary.
        store = re.fullmatch(rf"(\w+) = {LITERAL};", text)
        if decl or store:
            var = (decl or store)[1]
            if decl or var in available:
                for earlier in reversed(block.kids[:i]):
                    if (store and earlier.kind != "simple") or {var, "case", "goto", "return", "break",
                                                              "continue"} & set(s.t[earlier.i:earlier.j]):
                        break
                    at = s.pos[earlier.i][0]
                    yield "move", [(at, at, text + "\n" + indent), s.remove(n)]

        # A POD field copy through a named value can change the load/store schedule.
        m = re.fullmatch(rf"({FIELD}) = ({FIELD});", text)
        if m and s.t[n.j-2] in s.plain and re.split(r"->|\.", m[1])[-1] == s.t[n.j-2]:
            name = s.fresh(s.t[n.j-2], "Value")
            yield "temporary", [s.span(n.i, n.j, f"auto {name} = {m[2]};\n{indent}{m[1]} = {name};")]

        # Only the first comparison is unconditional. Never hoist the guarded side.
        m = re.match(rf"return [!(]*({FIELD}) (?:==|!=) ({FIELD})(?= && | \|\| |[);])", text)
        if m:
            for group in (1, 2):
                value = m[group]
                field = re.split(r"->|\.", value)[-1]
                if field not in s.plain:
                    continue
                name = s.fresh(field, "Value")
                new = text[:m.start(group)] + name + text[m.end(group):]
                yield "temporary", [s.span(n.i, n.j, f"auto {name} = {value};\n{indent}{new}")]

        # Compute a byte pointer before the preceding call, without moving either call.
        m = re.fullmatch(r"(\w+)\((\w+) \+ (0x[\da-fA-F]+|\d+)\);", text)
        if m and i and m[1] != "return":
            prev = block.kids[i-1]
            ptr = m[2]
            if not re.fullmatch(rf"\w+\({ptr} \+ (?:0x[\da-fA-F]+|\d+)\);", s.src(prev.i, prev.j)):
                continue
            # Only earlier pointer arithmetic is allowed; passing the local
            # itself to a reference parameter could let the call change it.
            decl = next((x for x in block.kids[:i-1] if re.fullmatch(
                rf"uint8\* {ptr} = \(\s*uint8\*\s*\)\w+;", s.src(x.i, x.j))), None)
            if not decl or any(s.t[k] == ptr and s.t[k+1] != "+" for k in range(decl.j, prev.i)):
                continue
            name = s.fresh("elementAddress")
            at = s.pos[prev.i][0]
            yield "address", [(at, at, f"auto {name} = {ptr} + {m[3]};\n{indent}"),
                              s.span(n.i, n.j, f"{m[1]}({name});")]

        # TArray is a plain pointer and two counters. Its empty initializer
        # can move without moving any accesses through the array.
        empty = re.fullmatch(r"TArray<\w+> (\w+) = \{\};", text)
        if empty:
            for other in block.kids[i+1:]:
                if other.kind != "simple" or empty[1] in s.t[other.i:other.j]:
                    break
                at = s.pos[other.j-1][1]
                yield "move", [s.remove(n), (at, at, "\n" + indent + text)]


def variants(text, rng):
    s = Source(text)
    if {"volatile", "operator", "goto"} & set(s.t):
        return
    choices = [edit for body in s.bodies for edit in edits(s, body)]
    for body in s.bodies:
        choices.extend(field_moves(s, body))
    rng.shuffle(choices)
    for kind, changes in choices:
        candidate = text
        for a, b, new in sorted(changes, reverse=True):
            candidate = candidate[:a] + new + candidate[b:]
        yield kind, candidate


def key(text):
    """The same source apart from layout and comments has the same key."""
    words = [w for w in LEX.findall(text) if not w.startswith(("//", "/*"))]
    return hashlib.sha1(" ".join(words).encode()).digest()


def untried(parent, rng, seen, limit, deadline):
    for kind, text in variants(parent, rng):
        if time.monotonic() >= deadline:
            break
        k = key(text)
        if k not in seen and len(text) <= limit:
            seen.add(k)
            yield kind, text


def score(text, va, funcs, game):
    """The checker's verdict: a bigger tuple is closer, (inf,) is a match, None is unusable."""
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / f"{va:x}.cpp"
        src.write_text(text, "utf-8", newline="\n")
        r = dds.check_file(src, funcs, game)
    if r.ok:
        return (float("inf"),), "MATCH"
    return r.score, r.summary or r.status


def permute(va, seconds, jobs, funcs, game, seed, stats, fresh=False):
    """(start score, best score, best text) after trying rewrites for 'seconds', or None if nothing scores."""
    path = dds.find_source(va) or dds.find_attempt(va) or dds.die(f"no file for 0x{va:x}")
    start = dds.SCORE_LINE.sub("", path.read_text("utf-8-sig"))
    judge = lambda text: score(text, va, funcs, game)  # noqa: E731
    first, summary = judge(start)
    if not first:
        print(f"0x{va:x}: the file does not score: {summary}", flush=True)
        return None
    print(f"0x{va:x}: start {summary}", flush=True)
    rng = random.Random(seed)
    best, best_text = first, start
    out = dds.LOCAL / "permute" / f"{va:x}.cpp"
    if not fresh and out.exists():  # go on from what an earlier run found
        text = out.read_text("utf-8")
        s, summary = judge(text)
        if s and s > best:
            best, best_text = s, text
            print(f"  from {out.relative_to(dds.ROOT)}: {summary}")
    seen = {key(start), key(best_text)}
    tried = usable = 0
    began = time.monotonic()
    deadline = began + seconds
    # Finish each neighbourhood once. Prefer gains, then explore ties and small losses.
    pool = [(best, best_text)]
    with ThreadPoolExecutor(jobs) as ex:
        while pool and time.monotonic() < deadline and best[0] != float("inf"):
            pool.sort(key=lambda item: item[0])
            _, parent = pool.pop()
            candidates = untried(parent, rng, seen, len(start) * 1.3, deadline)
            while best[0] != float("inf") and (batch := list(islice(candidates, jobs))):
                results = ex.map(judge, (text for _, text in batch))
                for (kind, text), (s, summary) in zip(batch, results):
                    tried += 1
                    usable += bool(s)
                    counts = stats.setdefault(kind, [0, 0, 0])
                    counts[0] += 1
                    counts[1] += bool(s) and s != best
                    counts[2] += bool(s) and s > best
                    if s and s > best:
                        best, best_text = s, text
                        print(f"  {time.monotonic() - began:5.0f}s  #{tried}: {summary}  <- {kind}", flush=True)
                    if s and s[0] >= best[0] - 3:
                        pool.append((s, text))
                        if len(pool) > 64:
                            pool.remove(min(pool, key=lambda item: item[0]))
    took = max(time.monotonic() - began, 0.001)
    print(f"  tried {tried} variants ({usable} compiled and scored) in {took:.0f}s = {tried / took:.1f}/s", flush=True)
    if best > first:
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(best_text, "utf-8", newline="\n")
    else:
        print("  nothing better")
    return first, best, best_text


def closest(funcs, game):
    """Every unsolved attempt that scores, the nearest to a match first."""
    ranked = []
    for p in dds.attempt_files():
        va = int(p.stem, 16)
        if dds.find_source(va):
            continue
        r = dds.check_file(p, funcs, game)
        m = re.search(r"(\d+) of (\d+) bytes right, (\d+) of (\d+)", r.summary)
        if m:
            ranked.append((int(m[4]) - int(m[3]), int(m[2]) - int(m[1]), va))
    return [va for *_, va in sorted(ranked)]


def low_priority():
    """The compilers inherit it, so the PC stays usable."""
    if os.name == "nt":
        import ctypes
        from ctypes import wintypes
        k = ctypes.windll.kernel32
        k.GetCurrentProcess.restype = wintypes.HANDLE
        k.SetPriorityClass.argtypes = [wintypes.HANDLE, wintypes.DWORD]
        k.SetPriorityClass(k.GetCurrentProcess(), 0x4000)  # below normal
    else:
        os.nice(10)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("addr", nargs="*", type=lambda x: int(x, 16))
    p.add_argument("--batch", action="store_true", help="all attempts, closest first")
    p.add_argument("--time", type=float, default=180, help="seconds per function")
    p.add_argument("--jobs", type=int, default=2, choices=range(1, 5), help="compilers at once")
    p.add_argument("--seed", type=int)
    p.add_argument("--fresh", action="store_true", help="ignore .local/permute results")
    a = p.parse_args()
    if bool(a.addr) == a.batch:
        p.error("give addresses or --batch")
    low_priority()
    funcs, game = dds.functions(), dds.load_game()
    stats = {}
    todo = closest(funcs, game) if a.batch else a.addr
    matched, better = [], []
    for i, va in enumerate(todo):
        if a.batch:
            print(f"[{i + 1}/{len(todo)}]", end=" ")
        try:
            found = permute(va, a.time, a.jobs, funcs, game, a.seed, stats, a.fresh)
        except Exception as e:  # one bad file must not end a long run
            print(f"0x{va:x}: gave up: {e!r}", flush=True)
            continue
        if not found:
            continue
        first, best, text = found
        if best <= first:
            continue
        solved = best[0] == float("inf")
        (matched if solved else better).append(va)
        out = f".local/permute/{va:x}.cpp"
        if not a.batch:
            old = dds.find_source(va) or dds.find_attempt(va)
            start = dds.SCORE_LINE.sub("", old.read_text("utf-8-sig"))
            sys.stdout.writelines(difflib.unified_diff(start.splitlines(True), text.splitlines(True), n=2))
        print(f"  {'MATCH' if solved else 'better'}: wrote {out}", flush=True)
    print(f"\n{len(matched)} matched {[hex(v) for v in matched]}, {len(better)} better {[hex(v) for v in better]}")
    print("kind            tried  changed score  improved")
    for kind, (tries, changed, gains) in sorted(stats.items(), key=lambda x: (-x[1][2], -x[1][1])):
        print(f"{kind:14} {tries:6} {changed:14} {gains:9}")


if __name__ == "__main__":
    main()
