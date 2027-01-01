#!/usr/bin/env python3
"""Try small source rewrites of an attempt and keep what comes closer to the game's code.

  python tools/permute.py 14046cfd0 140466800 --time 180
  python tools/permute.py --batch --time 120     every attempt, closest first; safe to leave running or stop

Reads src/game/<addr>.cpp or attempts/<addr>.cpp. Writes only to .local/permute, and goes on from there next time:
  <addr>.cpp       the best by the checker's own score (what 'dds.py save' compares)
  <addr>.near.cpp  the best by weighted cost, if that is another one
  <addr>.jsonl     the last run: seed, compiler, flags, and every try with its parent, edit, score and cost
The search follows the cost: instructions are lined up first, then a missing or other instruction costs much and
another register or stack slot little. LOOSE edits can change what the code does; the output names them.
Review the diff before use. Targets the project's plain data types and built-in operators, not general C++.
"""
import argparse
import difflib
import functools
import hashlib
import json
import math
import os
import random
import re
import struct
import subprocess
import sys
import tempfile
import time
from collections import Counter, namedtuple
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
ATOM = rf"(?:{FIELD}|\w+|-?\d+\.\d+f?)"
# Built-in operators whose sides can trade places; only between delimiters, so no precedence changes.
OPERANDS = re.compile(rf"(\(|(?<![=!<>])= |, |; |return |&& |\|\| )({ATOM}) (==|!=|<=|>=|<|>|[+*&|^]) ({ATOM})"
                      r"(?=\)|;|,| &&| \|\|| \?)")
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
JUMPS = {"return", "break", "continue", "case", "default", "goto", "delete", "new"}
PROTECTED = {"volatile", "operator", "goto"}

# These can change what the code does (order of memory accesses, a conversion): a person has to check them.
LOOSE = {"swap", "inline", "ternary", "type", "argument"}
# What to try for which difference: registers and stack slots follow order and lifetimes, branches follow shape.
ORDER = {"move", "store", "swap", "split", "temporary", "argument", "inline", "operands", "type", "address",
         "compound"}
SHAPE = {"invert", "nest", "early", "ternary", "loop", "operands"}


def written(toks):
    """Names a simple statement assigns, declares or steps."""
    out = {toks[k + 1] for k, t in enumerate(toks[:-1]) if t in ("++", "--")}
    for k, t in enumerate(toks):
        if re.fullmatch(r"(?:[-+*/%&|^]|<<|>>)?=|\+\+|--", t) and k:
            k, depth = k - 1, 0
            while k and (depth or toks[k] == "]"):  # the array, not its index
                depth += (toks[k] == "]") - (toks[k] == "[")
                k -= 1
            out.add(toks[k])
    return out if "=" in toks or len(toks) < 3 else out | {toks[-2]}  # a declaration without a value


def calls(toks):
    return sum(t == "(" and k > 0 and re.match(r"[A-Za-z_>]", toks[k - 1]) is not None
               and toks[k - 1] not in ("return", "sizeof") for k, t in enumerate(toks))


CALL_SKIP = {"if", "for", "while", "switch", "catch", "return", "sizeof", "alignof", "decltype",
             "noexcept", "static_assert", "typeid"}
DECL_START = {"{", ";", "}", ":", "(", ","}
DECL_QUALIFIERS = {"const", "static", "unsigned", "signed", "long", "short"}
WRITES = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=", "++", "--"}


def scan(text):
    """Tokens and (name, start, end) of every function body defined in the file."""
    found = [m for m in LEX.finditer(text) if not m[0].startswith(("//", "/*", "#")) and not m[0][:1].isspace()]
    t = [m[0] for m in found]
    pair, stack = {}, []
    for i, tok in enumerate(t):
        if tok in ("(", "[", "{"):
            stack.append(i)
        elif tok in (")", "]", "}") and stack:
            o = stack.pop()
            pair[o], pair[i] = i, o
    bodies = []
    i = 0
    while i < len(t):
        if t[i] == "{" and i and t[i - 1] in (")", "const"):
            end = i - 1 if t[i - 1] == ")" else i - 2
            opening = pair.get(end, -1)
            name = None
            if (opening > 1 and re.fullmatch(r"[A-Za-z_]\w*", t[opening - 1])
                    and t[opening - 2] not in (":", ",")):
                name = t[opening - 1]
            bodies.append((name, i + 1, pair.get(i, i)))
            i = pair.get(i, i) + 1
        else:
            i += 1
    return t, bodies


def calls_of(t, lo, hi):
    return Counter(t[k - 1] for k in range(max(lo, 1), hi)
                   if t[k] == "(" and re.fullmatch(r"[A-Za-z_]\w*", t[k - 1])
                   and t[k - 1] not in CALL_SKIP)


def local_decls(t, bodies):
    """(name, token index, body end) for declarations inside function bodies."""
    out = []
    for _, lo, hi in bodies:
        for k in range(lo, hi):
            typ = t[k]
            known = typ in ("auto", "FVector") or re.fullmatch(SCALAR, typ)
            generic = re.fullmatch(r"[A-Za-z_]\w*", typ) and typ not in CALL_SKIP
            if not (known or generic):
                continue
            p = k - 1
            if p >= lo and t[p] not in DECL_START and t[p] not in DECL_QUALIFIERS:
                continue
            n = k + 1
            while n < hi and t[n] in ("*", "&", "const"):
                n += 1
            if n >= hi or not re.fullmatch(r"[A-Za-z_]\w*", t[n]):
                continue
            after = t[n + 1] if n + 1 < hi else ""
            if after not in ("=", ";", ",", "["):
                continue
            out.append((t[n], n, hi))
    return out


def unused_locals(t, bodies):
    """Names of locals declared in a body but never read."""
    out = set()
    for name, decl, hi in local_decls(t, bodies):
        if not any(t[k] == name and (k == 0 or t[k - 1] not in (".", "->", "::"))
                   and (k + 1 >= len(t) or t[k + 1] not in WRITES)
                   for k in range(decl + 1, hi)):
            out.add(name)
    return out


def guard(start):
    """Reject candidates that drop a call or add an unused local."""
    def profile(text, called_before=frozenset()):
        t, bodies = scan(text)
        names = {name for name, _, _ in bodies if name}
        raw = [(name, calls_of(t, lo, hi)) for name, lo, hi in bodies]
        helpers = {}
        external = Counter()
        calls = set()
        for name, counted in raw:
            calls.update(counted)
            if name:
                helpers.setdefault(name, Counter()).update(counted)
            for callee, count in counted.items():
                if callee not in names:
                    external[callee] += count

        def expand(counted, seen):
            out = Counter()
            for callee, count in counted.items():
                if callee in names:
                    if callee not in seen:
                        for leaf, n in expand(helpers.get(callee, Counter()), seen | {callee}).items():
                            out[leaf] += n * count
                else:
                    out[callee] += count
            return out

        reached = Counter()
        for name, counted in raw:
            if name not in calls and name not in called_before:
                reached.update(expand(counted, frozenset()))
        return external, reached, unused_locals(t, bodies), frozenset(calls)

    ext0, reached0, unused0, called0 = profile(start)

    def ok(candidate):
        ext1, reached1, unused1, _ = profile(candidate, called0)
        return (all(ext1.get(k, 0) >= v for k, v in ext0.items())
                and all(reached1.get(k, 0) >= v for k, v in reached0.items())
                and unused1 <= unused0)

    return ok


def protected(s, i, j):
    return any(t in PROTECTED for t in s.t[i:j])


def body_header(s, body):
    k = body.i - 1
    while k >= 0 and s.t[k] not in (";", "}", "{"):
        k -= 1
    return k + 1, body.i


def shape_edits(s, n, indent):
    """Other ways to write the same if."""
    cond = s.src(*n.cond)
    if re.search(r"(?<![=<>!])=(?!=)|[;{}\"']", cond):
        return
    paren = lambda c: f"({c})" if re.search(r"\|\||\?|,", c) else c  # noqa: E731
    if len(n.kids) == 1:
        k, ands = n.cond[0], []
        while k < n.cond[1]:
            if s.t[k] in ("||", "?", ","):
                ands = []
                break
            if s.t[k] == "&&":
                ands.append(k)
            k = s.pair[k] + 1 if s.t[k] in ("(", "[") else k + 1
        body = s.src(n.kids[0].i, n.kids[0].j)
        for k in ands:
            yield "nest", [s.span(n.i, n.j, f"if ({s.src(n.cond[0], k)})\n{indent}{{\n{indent}if ("
                                            f"{s.src(k + 1, n.cond[1])})\n{indent}{body}\n{indent}}}")]
        inner = n.kids[0].kids[0] if n.kids[0].kind == "block" and len(n.kids[0].kids) == 1 else n.kids[0]
        if inner.kind == "if" and len(inner.kids) == 1:
            second = s.src(*inner.cond)
            if not re.search(r"(?<![=<>!])=(?!=)|[;{}]", second):
                yield "nest", [s.span(n.i, n.j, f"if ({paren(cond)} && {paren(second)})\n{indent}"
                                                + s.src(inner.kids[0].i, inner.kids[0].j))]
        return
    sides = []
    for kid in n.kids:
        kid = kid.kids[0] if kid.kind == "block" and len(kid.kids) == 1 else kid
        sides.append(re.fullmatch(rf"({FIELD}|\w+) = ([^;=?,\"']+);", s.src(kid.i, kid.j)))
    if all(sides) and sides[0][1] == sides[1][1]:
        yield "ternary", [s.span(n.i, n.j, f"{sides[0][1]} = {paren(cond)} ? {sides[0][2]} : {sides[1][2]};")]


def early_edits(s, body):
    """In a void function: a last 'if' against an early return."""
    head = s.text[:s.pos[body.i][0]].rstrip().splitlines()[-1]
    if protected(s, *body_header(s, body)):
        return
    if not re.match(r"\s*(?:(?:static|inline|__forceinline) )*void \w", head):
        return
    for n in body.kids:
        if (n.kind != "if" or len(n.kids) != 1 or protected(s, n.i, n.j)
                or "=" in s.t[n.cond[0]:n.cond[1]]):
            continue
        cond, then = s.src(*n.cond), n.kids[0]
        if n is body.kids[-1] and then.kind == "block" and then.kids:
            yield "early", [s.span(n.i, n.j, f"if (!({cond})) return;\n    "
                                             + s.src(then.kids[0].i, then.kids[-1].j))]
        elif (n is not body.kids[-1] and not protected(s, n.j, body.j - 1)
              and [t for t in s.t[then.i:then.j] if t not in "{}"] == ["return", ";"]):
            yield "early", [s.span(n.i, body.j - 1, f"if (!({cond}))\n    {{\n    {s.src(n.j, body.j - 1)}\n    }}")]


def plain_edits(s, block, i, indent):
    """Order, operands and temporaries of one simple statement."""
    n = block.kids[i]
    text, toks = s.src(n.i, n.j), s.t[n.i:n.j]
    names = set(toks)
    if names & JUMPS - {"return"}:
        return
    m = re.fullmatch(rf"({FIELD}|\w+) ([-+*&|^])= ([^;=,]+);", text)
    if m:
        value = m[3] if re.fullmatch(ATOM, m[3]) else f"({m[3]})"
        yield "compound", [s.span(n.i, n.j, f"{m[1]} = {m[1]} {m[2]} {value};")]
    m = re.fullmatch(rf"({FIELD}|\w+) = \1 ([-+*&|^]) ({ATOM});", text)
    if m:
        yield "compound", [s.span(n.i, n.j, f"{m[1]} {m[2]}= {m[3]};")]

    m = re.fullmatch(rf"(?:({SCALAR}) )?({FIELD}|\w+) = ((?:[^;=?]|[=!<>]=)+) \? ([^;=?:]+) : ([^;=?:]+);", text)
    if m and "," not in text:
        first = f"{m[1]} {m[2]};\n{indent}" if m[1] else ""
        yield "ternary", [s.span(n.i, n.j, f"{first}if ({m[3]})\n{indent}    {m[2]} = {m[4]};\n{indent}else\n"
                                           f"{indent}    {m[2]} = {m[5]};")]

    m = re.match(r"(u?int(?:32|64)) \w+(?: =|;)", text)
    if m:
        for other in {"int32": ("uint32", "int64"), "uint32": ("int32", "uint64"), "int64": ("uint64", "int32"),
                      "uint64": ("int64", "uint32")}[m[1]]:
            yield "type", [s.span(n.i, n.i + 1, other)]

    # Name one value the statement reads anyway: no guarded side, at most one call, one assignment.
    copy = re.fullmatch(rf"(?:\w+\*? \w+|{FIELD}) = {FIELD};", text)
    steps = sum(re.fullmatch(r"(?:[-+*/%&|^]|<<|>>)?=|\+\+|--", t) is not None for t in toks)
    if not copy and not names & {"&&", "||", "?"} and calls(toks) <= 1 and steps <= 1:
        for m in re.finditer(rf"(?<![\w.>&]){FIELD}(?!\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|[\w\[(.]|->|\+\+|--)", text):
            field = re.split(r"->|\.", m[0])[-1]
            if field in s.plain and not re.search(r"(?:&|\+\+|--)[\s(]*$", text[:m.start()]):
                name = s.fresh(field, "Value")
                # A called function could take it by reference and change the field.
                yield "argument" if calls(toks) else "temporary", [s.span(n.i, n.j, f"auto {name} = {m[0]};\n{indent}"
                                                     f"{text[:m.start()]}{name}{text[m.end():]}")]
    if i + 1 == len(block.kids):
        return

    after = block.kids[i + 1]
    if protected(s, after.i, after.j):
        return
    m = re.fullmatch(r"(?:const )?\w+\*? (\w+) = ([^;=?{},]+);", text)
    where = (after.i, after.j) if after.kind == "simple" else after.cond if after.kind == "if" else None
    if m and where and not calls(toks) and s.t.count(m[1]) == 2 and m[1] in s.t[where[0]:where[1]]:
        k = s.t.index(m[1], *where)
        value = m[2] if re.fullmatch(ATOM, m[2]) else f"({m[2]})"
        if s.t[k - 1] not in ("&", ".", "->") and s.t[k + 1] != "=":
            yield "inline", [s.remove(n), s.span(k, k + 1, value)]
    if after.kind == "simple" and "return" not in names:
        other = s.t[after.i:after.j]
        busy = calls(toks), calls(other)
        memory = {"->", ".", "*", "["}
        if (not JUMPS & set(other) and not written(toks) & set(other) and not written(other) & names
                and not all(busy) and not (busy[0] and memory & set(other)) and not (busy[1] and memory & names)):
            yield "swap", [s.span(n.i, n.j, s.src(after.i, after.j)), s.span(after.i, after.j, text)]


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
            if protected(s, n.i, n.j):
                run.clear()
                aliases.clear()
                continue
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
        if protected(s, block.i, block.j):
            return
        for child in block.kids:
            nested = unused.difference(s.t[block.i:block.kids[0].i]) if block.kind == "if" else frozenset()
            yield from edits(s, child, nested)
        return
    for i, n in enumerate(block.kids):
        if protected(s, n.i, n.j):
            continue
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
        if n.kind == "if":
            yield from shape_edits(s, n, indent)
        head = (n.i, n.j) if n.kind == "simple" else n.cond
        if head and not any(c in s.src(*head) for c in ('"', "'", "//", "/*")):
            # One token earlier, for the '(' or ';' that has to stand before the first operand.
            a, shown = s.pos[head[0] - 1][0], s.text[s.pos[head[0] - 1][0]:s.pos[min(head[1], len(s.t) - 1)][1]]
            for m in OPERANDS.finditer(shown):
                yield "operands", [(a + m.start(2), a + m.end(4), f"{m[4]} {FLIP.get(m[3], m[3])} {m[2]}")]
        if n.kind != "simple" or any(c in text for c in ('"', "'", "//", "/*")):
            continue
        yield from plain_edits(s, block, i, indent)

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
                    if (store and earlier.kind != "simple") or protected(s, earlier.i, earlier.j) or {
                            var, "case", "goto", "return", "break", "continue"} & set(s.t[earlier.i:earlier.j]):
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


def variants(text, rng, aim=frozenset()):
    """Every single edit, in random order; the kinds in 'aim' come sooner, and no kind crowds out the others."""
    s = Source(text)
    ok = guard(text)
    choices = []
    for body in s.bodies:
        if protected(s, *body_header(s, body)):
            continue
        choices.extend(edits(s, body))
        choices.extend(field_moves(s, body))
        choices.extend(early_edits(s, body))
    many = Counter(kind for kind, _ in choices)
    choices.sort(key=lambda c: rng.random() ** (math.sqrt(many[c[0]]) / (3 if c[0] in aim else 1)), reverse=True)
    for kind, changes in choices:
        candidate = text
        for a, b, new in sorted(changes, reverse=True):
            candidate = candidate[:a] + new + candidate[b:]
        if ok(candidate):
            yield kind, candidate


def key(text):
    """The same source apart from layout and comments has the same key."""
    words = [w for w in LEX.findall(text) if not w.startswith(("//", "/*"))]
    return hashlib.sha1(" ".join(words).encode()).digest()


def untried(parent, rng, seen, limit, aim):
    for kind, text in variants(parent, rng, aim):
        k = key(text)
        if k not in seen and len(text) <= limit:
            seen.add(k)
            yield kind, text


# ---------------------------------------------------------------- how close

GAP = 10  # an instruction only one side has
STACK = re.compile(r"\[rsp(?: \+ \w+)?\]|\[rbp(?: [-+] \w+)?\]")
REGISTER = re.compile(r"\b(?:[er]?(?:[abcd]x|[sd]i|[sb]p)|[abcd][lh]|[sd]il|[sb]pl|r\d+[dwb]?|xmm\d+)\b")


def width(reg):
    if reg.startswith("xmm"):
        return 16
    if reg[0] == "r":
        return {"d": 4, "w": 2, "b": 1}.get(reg[-1], 8) if reg[1].isdigit() else 8
    return 4 if reg[0] == "e" else 1 if reg[-1] in "lh" else 2


@functools.lru_cache(200_000)
def pair_cost(game, ours):
    """(cost, kind) of two lined-up instructions, as 'show' prints them without their offset."""
    if game == ours:
        return 0, None
    (a, _, note), (b, _, our_note) = game.partition("   ; "), ours.partition("   ; ")
    (op, _, a), (our_op, _, b) = a.strip().partition(" "), b.strip().partition(" ")
    a, b = a.strip(), b.strip()
    if op != our_op:
        return (12, "branch") if op[0] == our_op[0] == "j" else (18, "instruction")
    if op[0] == "j" and a.startswith("+") and b.startswith("+"):
        return 1, "jump distance"  # mostly the echo of another difference
    if note and not our_note:
        note = ""  # the checker fills in our address only where the game has one at the same offset
        a, b = re.sub(r"0x\w+", "", a), re.sub(r"0x\w+", "", b)
        if a == b:
            return 1, "unplaced address"
    if STACK.sub("[S]", a) == STACK.sub("[S]", b) and note == our_note:
        return 1, "stack slot"
    regs, our_regs = REGISTER.findall(a), REGISTER.findall(b)
    if REGISTER.sub("R", STACK.sub("[S]", a)) == REGISTER.sub("R", STACK.sub("[S]", b)) and note == our_note:
        return (2, "register") if [*map(width, regs)] == [*map(width, our_regs)] else (6, "width")
    return 8, "operand"


def distance(lines):
    """(cost, Counter of difference kinds) from the checker's GAME/YOURS lines."""
    total, kinds, game, ours = 0, Counter(), [], []
    for line in [*lines, ""]:
        side = {"GAME  ": game, "YOURS ": ours}.get(line[:6])
        if side is not None:
            side.append(re.sub(r"^  \+\w+", "", line[6:]))
        elif game or ours:
            total += align(tuple(game), tuple(ours), kinds)
            game, ours = [], []
    return total, kinds


def align(game, ours, kinds):
    """The cheapest way to line up two runs of instructions. Adds the kinds of difference; returns the cost."""
    if len(game) * len(ours) > 60_000:  # rare and far off: too slow to do exactly
        kinds["missing"] += len(game)
        kinds["extra"] += len(ours)
        return GAP * (len(game) + len(ours))
    rows = [[GAP * j for j in range(len(ours) + 1)]]
    for g in game:
        above, row = rows[-1], [rows[-1][0] + GAP]
        left = row[0]
        for j, o in enumerate(ours):
            left = min(above[j] + pair_cost(g, o)[0], above[j + 1] + GAP, left + GAP)
            row.append(left)
        rows.append(row)
    i, j = len(game), len(ours)
    while i or j:
        if i and j:
            cost, kind = pair_cost(game[i - 1], ours[j - 1])
            if rows[i][j] == rows[i - 1][j - 1] + cost:
                i, j = i - 1, j - 1
                if kind:
                    kinds[kind] += 1
                continue
        if i and rows[i][j] == rows[i - 1][j] + GAP:
            i -= 1
            kinds["missing"] += 1
        else:
            j -= 1
            kinds["extra"] += 1
    return rows[-1][-1]


def aim_at(kinds):
    """The edits that fit the differences that are left."""
    aim = set()
    if kinds["register"] or kinds["stack slot"]:
        aim |= ORDER
    if kinds["branch"] or kinds["instruction"] or kinds["missing"]:
        aim |= SHAPE
    return aim


# score is the checker's (bigger is closer, (inf,) a match, None unusable), cost is ours (smaller is closer),
# output tells different machine code apart.
Verdict = namedtuple("Verdict", "score summary cost kinds output")


def score(text, va, funcs, game):
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / f"{va:x}.cpp"
        src.write_text(text, "utf-8", newline="\n")
        try:
            with dds.symbol_warnings(False):
                r = dds.check_file(src, funcs, game)
            if r.ok:
                wrong = unwind_problem(src, va, game, int(funcs[va]["size"]))
                if wrong:
                    return Verdict(None, f"the bytes match but {wrong}", 0, Counter(), 0)
                return Verdict((float("inf"),), "MATCH", 0, Counter(), 0)
        except (subprocess.TimeoutExpired, OSError) as e:  # one bad variant must not end the function
            return Verdict(None, type(e).__name__, 0, Counter(), 0)
    if not r.score:
        return Verdict(None, r.summary or r.status, 0, Counter(), 0)
    cost, kinds = distance(r.lines)
    problems = -r.score[3]
    kinds["wrong name or constant"] += problems
    return Verdict(r.score, r.summary, cost + GAP * problems, +kinds, hash((r.score, *r.lines)))


# ---------------------------------------------------------------- what the checker does not compare

GS_HANDLER = 0x141e39a3c  # __GSHandlerCheck, the only handler any function of the goal has


def unwind_info(read, handler, at):
    """(prologue codes, handler, its data) or (codes, 'chained', None) of the UNWIND_INFO at 'at'."""
    head = read(at, 4)
    end = 4 + 2 * (head[2] + 1 & ~1)
    codes, flags = read(at, 4 + 2 * head[2]), head[0] >> 3
    if flags & 4:
        return codes, "chained", None
    if flags & 3:
        who = handler(at + end)
        return codes, who, read(at + end + 4, 4) if who == GS_HANDLER else None
    return codes, None, None


def game_unwind(game, va, length):
    """[(start, end, info)] of every piece of the function, offsets from its first byte."""
    start, size = game.pdata
    table = game.read(dds.BASE + start, size)
    entry = lambda i: struct.unpack_from("<III", table, 12 * i)  # noqa: E731
    lo, hi = 0, size // 12
    while lo < hi:
        mid = (lo + hi) // 2
        if entry(mid)[0] and entry(mid)[0] < va - dds.BASE:
            lo = mid + 1
        else:
            hi = mid
    end = va - dds.BASE + length
    out = []
    while lo < size // 12 and va - dds.BASE <= entry(lo)[0] < end:
        a, b, info = entry(lo)
        address = lambda at: dds.BASE + struct.unpack("<I", game.read(dds.BASE + at, 4))[0]  # noqa: E731
        out.append((a + dds.BASE - va, b + dds.BASE - va,
                    unwind_info(lambda at, n: game.read(dds.BASE + at, n), address, info)))
        lo += 1
    return out


def object_unwind(obj, name):
    _, start, sec, _, _ = next(s for s in obj.syms.values()
                               if s[2] > 0 and s[3] == 0x20 and name in (s[0], dds.plain(s[0])))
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
            handlers = {off: obj.syms[sym][0] for off, sym, _ in obj.secs[x - 1][3]}
            handler = lambda at: GS_HANDLER if handlers.get(at) == "__GSHandlerCheck" else handlers.get(at)  # noqa: E731
            out.append((a - start, b - start, unwind_info(lambda at, n: obj.data(x)[at:at + n], handler, info)))
    return sorted(out, key=lambda e: e[:2])


def unwind_problem(src, va, game, length):
    """dds.py proves every byte, length and address; this adds the function's exception table entries."""
    with tempfile.TemporaryDirectory() as tmp:
        copy = Path(tmp) / src.name
        copy.write_bytes(src.read_bytes())
        ok, _ = dds.compile_file(copy, Path(tmp) / "a.obj")
        if not ok:
            return "it did not compile a second time"
        ours = object_unwind(dds.Obj(Path(tmp) / "a.obj"), dds.header(src.read_text("utf-8-sig"))[1])
    if ours != game_unwind(game, va, length):
        return "its exception table (prologue, pieces or handler) differs from the game's"
    return None


def prove_compiler(funcs, game):
    """Search only with a compiler and flags that still reproduce a solved function."""
    solved = next(iter(dds.solved_files()), None)
    if solved:
        r = dds.check_file(solved, funcs, game)
        if not r.ok:
            dds.die(f"{solved.name} is solved but gives {r.status} here: the compiler, its flags or a header is wrong")


@functools.lru_cache(1)
def features(funcs, game):
    """{address: (pairs of neighbouring mnemonics, addresses used, size)} and how many functions use an address."""
    out = {}
    for va, f in funcs.items():
        if f["kind"] == "game":
            code = game.read(va, int(f["size"]))
            ops = [i.mnemonic for i in dds.disasm(code, va)]
            out[va] = Counter(zip(ops, ops[1:])), set(dds.address_fields(code, va).values()), len(code)
    return out, Counter(t for _, used, _ in out.values() for t in used)


def similar(va, funcs, game, count=3):
    """The solved functions most like this one, as a hint for whoever goes on.

    The idea is Callscope's (MIT, github.com/fo4sf/callscope): instruction pairs plus shared callees, where a
    callee that everything uses says little. No code taken."""
    known, users = features(Frozen(funcs), game)
    pairs, used, size = known[va]
    rare = lambda ts: sum(math.log(len(known) / users[t]) for t in ts)  # noqa: E731
    norm = lambda c: math.sqrt(sum(n * n for n in c.values())) or 1  # noqa: E731
    ranked = []
    for p in dds.solved_files():
        other = int(p.stem, 16)
        if other == va or other not in known:
            continue
        theirs, their_used, their_size = known[other]
        code = sum(n * theirs[k] for k, n in pairs.items()) / (norm(pairs) * norm(theirs))
        shared = rare(used & their_used) / (rare(used | their_used) or 1)
        ranked.append((0.5 * code + 0.3 * shared + 0.2 * min(size, their_size) / max(size, their_size), other))
    return ", ".join(f"0x{v:x} ({100 * how:.0f}%)" for how, v in sorted(ranked, reverse=True)[:count]) or "none"


class Frozen(dict):
    """functions.csv never changes during a run, so it may be a cache key."""
    __hash__ = object.__hash__

    def __eq__(self, other):
        return True


# ---------------------------------------------------------------- the search

POOL = 96        # sources to go on from
SPARE = 400      # others that compile, for restarts: far off, or one more with the same machine code
SAME_OUTPUT = 8  # sources in the pool with the same machine code
STALL = 400      # tries without progress before starting again from other sources
GIVE_UP = 5      # such restarts in a row before a function counts as stuck


def store(path, text):
    """Whole or not at all, also when the run is killed."""
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(f".{os.getpid()}.tmp")
    tmp.write_text(text, "utf-8", newline="\n")
    os.replace(tmp, path)


def permute(va, seconds, jobs, funcs, game, seed, stats, fresh=False):
    """(start score, best score, best text, what is left) after trying rewrites, or None if nothing scores."""
    path = dds.find_source(va) or dds.find_attempt(va) or dds.die(f"no file for 0x{va:x}")
    start = dds.SCORE_LINE.sub("", path.read_text("utf-8-sig"))
    judge = lambda text: score(text, va, funcs, game)  # noqa: E731
    first = judge(start)
    if not first.score:
        print(f"0x{va:x}: the file does not score: {first.summary}", flush=True)
        return None
    print(f"0x{va:x}: start {first.summary}", flush=True)
    seed = random.randrange(1 << 32) if seed is None else seed
    rng = random.Random(seed)
    folder = dds.LOCAL / "permute"
    out, near_out = folder / f"{va:x}.cpp", folder / f"{va:x}.near.cpp"
    # best: by the checker's score. near: by cost, which is what the search follows.
    best, best_text, best_kinds = first, start, ()
    near, near_text = first, start
    allowed = guard(start)
    seen, pool, spare, ids = {key(start)}, [], [], 1

    def enter(verdict, text, number, edits):
        item = (verdict.cost, number, untried(text, rng, seen, len(start) * 1.3, aim_at(verdict.kinds)), verdict,
                edits)
        close = verdict.cost <= near.cost * 1.25 + 3 * GAP
        if close and sum(other[3].output == verdict.output for other in pool) < SAME_OUTPUT:
            pool.append(item)
        elif len(spare) < SPARE:
            spare.append(item)
        else:
            spare[rng.randrange(SPARE)] = item

    enter(first, start, 0, ())
    for p in () if fresh else (out, near_out):  # go on from what an earlier run found
        text = p.read_text("utf-8") if p.exists() else start
        if not allowed(text):
            p.unlink(missing_ok=True)
            continue
        if key(text) in seen:
            continue
        seen.add(key(text))
        v = judge(text)
        if v.score:
            enter(v, text, ids, ("earlier run",))
            ids += 1
            if v.cost < near.cost:
                near, near_text = v, text
            if v.score > best.score:
                best, best_text, best_kinds = v, text, ("earlier run",)
                print(f"  from {p.relative_to(dds.LOCAL.parent)}: {v.summary}", flush=True)
    folder.mkdir(parents=True, exist_ok=True)
    tried = usable = stall = restarts = 0
    began = time.monotonic()
    deadline = began + seconds
    solved = lambda: best.score[0] == float("inf")  # noqa: E731
    with ThreadPoolExecutor(jobs) as ex, open(folder / f"{va:x}.jsonl", "w", encoding="utf-8") as log:
        note = lambda **row: log.write(json.dumps(row) + "\n")  # noqa: E731
        note(address=f"0x{va:x}", seed=seed, jobs=jobs, seconds=seconds, compiler=compiler(), flags=dds.FLAGS,
             source=key(start).hex(), score=first.score, cost=first.cost)
        while (pool or spare) and time.monotonic() < deadline and not solved():
            if not pool:
                spare.sort(key=lambda item: item[:2])
                pool, spare = spare[:POOL // 4], spare[POOL // 4:]
            # Mostly the nearest source; the longer nothing helps, the more often a worse one.
            pool.sort(key=lambda item: item[:2])
            at = min(int(rng.expovariate(1) * (0.7 + 6 * stall / STALL)), len(pool) - 1)
            _, parent, candidates, _, edits = pool[at]
            batch = list(islice(candidates, jobs * 4))
            if not batch:
                del pool[at]  # every edit of it has been tried
                continue
            stall += len(batch)
            for (kind, text), v in zip(batch, ex.map(judge, (text for _, text in batch))):
                tried += 1
                usable += bool(v.score)
                counts = stats.setdefault(kind, [0, 0, 0])
                counts[0] += 1
                number, ids = ids, ids + 1
                note(id=number, parent=parent, edit=kind, score="MATCH" if v.summary == "MATCH" else v.score, cost=v.cost)
                if not v.score:
                    if v.summary.startswith("the bytes match"):
                        print(f"  not accepted: {v.summary}", flush=True)
                    continue
                counts[1] += v.score != best.score
                if v.score > best.score:
                    counts[2] += 1
                    best, best_text, best_kinds = v, text, (*edits, kind)
                    stall = restarts = 0
                    store(out, text)
                    log.flush()
                    print(f"  {time.monotonic() - began:5.0f}s  #{tried}: {v.summary}  <- {kind}", flush=True)
                if v.cost < near.cost:
                    near, near_text = v, text
                    stall = restarts = 0
                    store(near_out, text)
                enter(v, text, number, (*edits, kind))
            if len(pool) > POOL:
                pool.sort(key=lambda item: item[:2])
                del pool[POOL:]
            if stall >= STALL:
                stall, restarts = 0, restarts + 1
                if restarts == GIVE_UP:
                    break
                # Start again from a few of the pool and as many that looked worse.
                old = pool + spare
                pool = rng.sample(pool, len(pool) // 4) + rng.sample(spare, min(len(spare), POOL // 4))
                spare = [item for item in old if item not in pool][:SPARE]
    if near_text == best_text:
        near_out.unlink(missing_ok=True)
    took = max(time.monotonic() - began, 0.001)
    if not solved() and time.monotonic() < deadline:
        print("  stuck: " + ("no progress after several restarts" if pool or spare else "every edit was tried")
              + "; it needs a person or an AI", flush=True)
    print(f"  tried {tried} variants ({usable} compiled and scored) in {took:.0f}s = {tried / took:.1f}/s", flush=True)
    print(f"  weighted cost {first.cost} -> {near.cost}", flush=True)
    loose = sorted(LOOSE & set(best_kinds))
    if loose or "earlier run" in best_kinds:
        print(f"  check the meaning by hand: {', '.join(loose) or 'edits of an earlier run'}", flush=True)
    if best.score <= first.score:
        print("  nothing better")
    left = ", ".join(f"{n} {kind}" for kind, n in near.kinds.most_common()) or "nothing"
    return first.score, best.score, best_text, left


def compiler():
    sys.path.insert(0, str(dds.ROOT / "tools"))
    import get_compiler
    cl = get_compiler.find_cl()
    return cl.parents[3].name if cl else None


def closest(funcs, game):
    """Every unsolved attempt that scores, the nearest to a match first."""
    ranked = []
    for p in dds.attempt_files():
        va = int(p.stem, 16)
        if not dds.find_source(va):
            v = score(p.read_text("utf-8-sig"), va, funcs, game)
            if v.score:
                ranked.append((v.cost, va))
    return [va for _, va in sorted(ranked)]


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
    dds.disasm = functools.lru_cache(32)(dds.disasm)  # the game's side, and output the compiler repeats
    funcs, game = dds.functions(), dds.load_game()
    prove_compiler(funcs, game)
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
        first, best, text, mismatch = found
        if best[0] != float("inf"):
            print(f"  left: {mismatch}; most alike solved: {similar(va, funcs, game)}", flush=True)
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
