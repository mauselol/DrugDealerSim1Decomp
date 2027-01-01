import io
import json
import random
import subprocess
import tempfile
import unittest
from collections import Counter
from contextlib import redirect_stdout
from pathlib import Path
from unittest.mock import patch

from tools import permute
from tools.permute import variants


def verdict(score, summary, cost):
    return permute.Verdict(score, summary, cost, Counter(), 0)


def rewrites(body, kind):
    source = "void example()\n{\n    " + body + "\n}\n"
    return [text for k, text in variants(source, random.Random(42)) if k == kind]


class PermuteTests(unittest.TestCase):
    def test_address_keeps_call_order(self):
        body = "uint8* data = (uint8*)self;\n    Free(data + 32);\n    Clear(data + 16);"
        result, = rewrites(body, "address")
        self.assertIn("auto elementAddress = data + 16;\n    Free(data + 32);\n    Clear(elementAddress);", result)
        self.assertFalse(rewrites(body.replace("Free", "Remember(data); Free"), "address"))

    def test_guarded_field_stays_guarded(self):
        results = rewrites("struct Item {\n    int32 id;\n};\n    return !(a.id == b.id && a.ptr->num == b.ptr->num);", "temporary")
        self.assertEqual(len(results), 2)
        for result in results:
            self.assertIn("&& a.ptr->num == b.ptr->num", result)
        self.assertFalse(rewrites("return a.ptr && a.ptr->num == b.num;", "temporary"))

    def test_move_cannot_cross_use_or_escape(self):
        self.assertTrue(rewrites("float value; if (ok) { Work(); value = 1.0f; }", "move"))
        for stmt in ("Keep(&value);", "Keep(value);", "value = 2.0f;"):
            self.assertFalse(rewrites(f"float value; {stmt} Work(); value = 1.0f;", "move"))
        self.assertFalse(rewrites("Work(); value = 1.0f;", "move"))

    def test_split_preserves_initialization_order(self):
        result, = rewrites("int32 num = Read(a, b);", "split")
        self.assertIn("int32 num;\n    num = Read(a, b);", result)
        self.assertFalse(rewrites("int32 num = 1, other = 2;", "split"))

    def test_array_stops_at_first_use(self):
        result, = rewrites("TArray<int32> items = {};\n    Work();\n    Fill(items);\n    More();", "move")
        self.assertIn("Work();\n    TArray<int32> items = {};\n    Fill(items);", result)

    def test_store_stops_at_same_field_and_calls(self):
        source = """#include "types/Sample.h"
void Reset(Sample* obj)
{
    obj->a = 1;
    obj->b = 2;
    obj->a = 3;
    Observe(obj);
    obj->b = 4;
}
"""
        with tempfile.TemporaryDirectory() as tmp, patch("dds.SRC", Path(tmp)):
            header = Path(tmp) / "include/types/Sample.h"
            header.parent.mkdir(parents=True)
            header.write_text("struct Sample {\n    int32 a;\n    int32 b;\n};\n")
            results = [t for k, t in variants(source, random.Random(42)) if k == "store"]
        self.assertEqual(len(results), 2)
        for result in results:
            self.assertLess(result.index("a = 1"), result.index("a = 3"))
            self.assertLess(result.index("Observe"), result.index("b = 4"))

    def test_guard_rejects_dropped_call_and_new_unused_local(self):
        start = (
            "static inline int Twice(int x) { return Read(x) + Read(x); }\n"
            "void f()\n{\n    int a = Twice(1);\n}\n"
        )
        allow = permute.guard(start)
        self.assertTrue(allow(start))
        self.assertFalse(allow(start.replace("Twice(1)", "1")))
        self.assertFalse(allow(start.replace("Read(x) + Read(x)", "Read(x)")))
        self.assertTrue(allow(start.replace("Twice(1)", "Read(1) + Read(1)")))
        self.assertTrue(allow("void f()\n{\n    int a = Read(1) + Read(1);\n}\n"))
        self.assertFalse(allow(start.replace("    int a = Twice(1);",
                                            "    int a = Twice(1);\n    auto spare = self->field;")))
        self.assertTrue(allow(start.replace("    int a = Twice(1);",
                                           "    int a = Twice(1);\n    auto spare = self->field;\n    Use(spare);")))

    def test_protected_tokens_only_skip_their_own_code(self):
        source = """struct Box
{
    int32 value;
    __forceinline const wchar_t* operator*() const { return text; }
};

void guarded(int32 a, int32 b, int32* out)
{
    volatile int32 flag = 0;
    if (a < b) Work();
    goto done;
done:
    *out = 1;
}

void clean(int32 a, int32 b)
{
    if (a < b) Work();
}
"""
        results = list(variants(source, random.Random(1)))
        self.assertTrue(results)
        for _, result in results:
            self.assertIn("operator*() const { return text; }", result)
            self.assertIn("volatile int32 flag = 0;", result)
            self.assertIn("goto done;", result)
            self.assertIn("done:\n    *out = 1;", result)
        self.assertTrue(any("if (b > a) Work();" in text for _, text in results))

    def test_equal_score_can_lead_to_match(self):
        source = "void example()\n{\n    int a = Read();\n    int b = Read();\n}\n"
        seen = set()

        def score(text, *_):
            self.assertNotIn(permute.key(text), seen)
            seen.add(permute.key(text))
            if "int a;" in text and "int b;" in text:
                return verdict((float("inf"),), "MATCH", 0)
            return verdict((1,), "tie", 10)

        with tempfile.TemporaryDirectory() as tmp, patch("dds.LOCAL", Path(tmp)):
            path = Path(tmp) / "1.cpp"
            path.write_text(source)
            log = io.StringIO()
            with patch("dds.find_source", return_value=path), patch.object(permute, "score", score), redirect_stdout(log):
                permute.permute(1, 5, 1, None, None, 42, {})
            self.assertIn("0x1: start tie", log.getvalue())
            self.assertIn("MATCH  <- split", log.getvalue())
            self.assertEqual(source, path.read_text())
            self.assertTrue((Path(tmp) / "permute/1.cpp").is_file())
            run, *tries = [json.loads(line) for line in (Path(tmp) / "permute/1.jsonl").read_text().splitlines()]
            self.assertEqual(run["seed"], 42)
            self.assertIn("MATCH", [row["score"] for row in tries])
            self.assertFalse(list(Path(tmp).rglob("*.tmp")))

    def test_operands_trade_places_only_between_delimiters(self):
        self.assertIn("if (b > a)", rewrites("if (a < b) Work();", "operands")[0])
        self.assertIn("x = o->n + 2;", rewrites("x = 2 + o->n;", "operands")[0])
        for body in ("x = a - b + c;", "x = a == b & c;", "x = Read() + b;", "x = a - b;"):
            self.assertFalse(rewrites(body, "operands"), body)

    def test_nest_keeps_else_and_or(self):
        self.assertIn("if (a)\n    {\n    if (b)\n    Work();", rewrites("if (a && b) Work();", "nest")[0])
        self.assertIn("if ((a || b) && c)", rewrites("if (a || b) { if (c) Work(); }", "nest")[0])
        for body in ("if (a && b) Work(); else Rest();", "if (a && b || c) Work();"):
            self.assertFalse(rewrites(body, "nest"), body)

    def test_early_return_only_in_void_functions(self):
        body = "Begin();\n    if (a)\n    {\n        Work();\n    }"
        self.assertIn("if (!(a)) return;\n    Work();", rewrites(body, "early")[0])
        text = f"int example()\n{{\n    {body}\n}}\n"
        self.assertFalse([k for k, _ in variants(text, random.Random(1)) if k == "early"])

    def test_swap_needs_independent_statements(self):
        self.assertTrue(rewrites("a->x = 1; b->y = c;", "swap"))
        for body in ("x = 1; y = x;", "v[i] = 1; y = v[j];", "Work(); Rest();", "Work(); a->x = 1;", "x = 1; return;"):
            self.assertFalse(rewrites(body, "swap"), body)

    def test_named_argument_is_marked_loose(self):
        body = "struct Item {\n    int32 id;\n};\n    Work(a->id);"
        self.assertTrue(rewrites(body, "argument"))
        self.assertFalse(rewrites(body, "temporary"))
        self.assertIn("argument", permute.LOOSE)
        self.assertFalse(rewrites(body.replace("a->id", "&a->id"), "argument"))

    def test_cost_weighs_the_kind_of_difference(self):
        def cost(*lines):
            return permute.distance(lines)

        def pair(a, b):
            return cost("GAME    +000  " + a, "YOURS   +000  " + b)

        self.assertEqual(cost("        +000  ret     "), (0, Counter()))
        self.assertEqual(pair("mov     rbx, rcx", "mov     rdi, rcx")[1], Counter(register=1))
        self.assertEqual(pair("mov     eax, [rsp + 0x20]", "mov     eax, [rsp + 0x28]")[1], Counter({"stack slot": 1}))
        self.assertEqual(pair("mov     eax, ecx", "mov     rax, rcx")[1], Counter(width=1))
        self.assertEqual(pair("je      +010", "jne     +010")[1], Counter(branch=1))
        self.assertLess(pair("mov     rbx, rcx", "mov     rdi, rcx")[0], pair("add     rbx, 1", "add     rbx, 2")[0])
        # One missing instruction must not make everything after it wrong.
        self.assertEqual(cost("GAME    +000  push    rbx", "GAME    +001  mov     rbx, rcx", "GAME    +004  ret     ",
                              "YOURS   +000  mov     rdi, rcx", "YOURS   +003  ret     ")[1],
                         Counter(missing=1, register=1))

    def test_compiler_timeout_only_loses_the_variant(self):
        with patch("dds.check_file", side_effect=subprocess.TimeoutExpired("cl", 1)):
            self.assertIsNone(permute.score("", 1, {}, None).score)

    def test_match_needs_the_same_exception_table(self):
        match = patch("dds.check_file", return_value=permute.dds.Result("MATCH"))
        for wrong, summary in ((None, "MATCH"), ("its exception table differs", "the bytes match but")):
            with match, patch.object(permute.dds, "unwind_problem", return_value=wrong):
                v = permute.score("", 1, {1: {"size": 1}}, None)
            self.assertEqual(bool(v.score), wrong is None)
            self.assertIn(summary, v.summary)

    def test_unwind_info(self):
        gs = bytes([0x19, 4, 1, 0, 4, 0x42, 0, 0]) + bytes(4) + b"\x30\0\0\0"
        read = lambda at, n: gs[at:at + n]  # noqa: E731
        self.assertEqual(permute.dds.unwind_info(read, lambda at: permute.dds.GS_HANDLER, 0),
                         (gs[:6], permute.dds.GS_HANDLER, b"\x30\0\0\0"))
        self.assertNotEqual(permute.dds.unwind_info(read, lambda at: "__CxxFrameHandler4", 0),
                            permute.dds.unwind_info(read, lambda at: permute.dds.GS_HANDLER, 0))
