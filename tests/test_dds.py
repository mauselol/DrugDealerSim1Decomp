"""The checker must accept right answers and refuse everything else.

  python -m unittest discover -s tests
"""
import io
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
import dds  # noqa: E402

try:
    GAME = dds.load_game()
except SystemExit:
    GAME = None

CALLS = "1404885f0"         # calls another function
CONSTANT = "140477230"      # uses a float constant
SIMPLE = "14047b0d0"
RECURSIVE = """// address: 0x140499230
// name: InverseLerp
#include "core.h"

float InverseLerp(float from, float to, float value, bool unbound)
{
    if (!unbound) {
        if (from > to)
            return 1.0f - InverseLerp(to, from, value, false);
        if (!(value > from))
            return 0.0f;
        if (value >= to)
            return 1.0f;
    } else if (from > to) {
        return 1.0f - (value - to) / (from - to);
    }
    return (value - from) / (to - from);
}
"""
# The game calls IsAvailable here; this calls itself instead.
CALLS_ITSELF = """// address: 0x14047b160
// name: ABU_UpgradeLineActor::HasAllUpgrades
#include "core.h"

struct Line { uint8 unknown[0x328]; int32 level; uint8 more[0x14]; int32 maxLevel; };

namespace ABU_UpgradeLineActor {
bool HasAllUpgrades(Line* line)
{
    if (HasAllUpgrades(line) == true)
        return line->level == line->maxLevel;
    return false;
}
}
"""


class Checker(unittest.TestCase):
    def check(self, addr, *swaps, ci=False):
        text = (dds.SRC / "game" / f"{addr}.cpp").read_text("utf-8")
        for old, new in swaps:
            self.assertIn(old, text)
            text = text.replace(old, new)
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{addr}.cpp"
            f.write_text(text, "utf-8")
            return dds.check_file(f, dds.functions(), None if ci else GAME).status

    def test_right_answers_match_without_the_game(self):
        for addr in (CALLS, CONSTANT, SIMPLE):
            self.assertEqual(self.check(addr, ci=True), "MATCH")

    def test_wrong_code_is_different_without_the_game(self):
        self.assertEqual(self.check(SIMPLE, (" * ", " + "), ci=True), "DIFFERENT")

    def test_undeclared_target(self):
        self.assertEqual(self.check(CALLS, ("// uses:", "// note:"), ci=True), "WRONG TARGET")

    def source(self, addr, text, ci=False):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{addr}.cpp"
            f.write_text(text, "utf-8")
            return dds.check_file(f, dds.functions(), None if ci else GAME).status

    def test_real_recursion_matches(self):
        self.assertEqual(self.source("140499230", RECURSIVE, ci=True), "MATCH")
        if GAME:
            self.assertEqual(self.source("140499230", RECURSIVE), "MATCH")

    def test_calling_itself_is_not_calling_another(self):
        self.assertEqual(self.source("14047b160", CALLS_ITSELF, ci=True), "DIFFERENT")
        if GAME:
            self.assertEqual(self.source("14047b160", CALLS_ITSELF), "DIFFERENT")

    def test_known_names_must_be_used(self):
        self.assertEqual(self.check(CALLS, ("ABU_UpgradeLineActor::ProcessForLevel =", "Other ="),
                                    ("    ProcessForLevel(CurrentLevel);", "    Other(this, CurrentLevel);"),
                                    ("\nvoid ABU", "\nvoid Other(void*, int);\nvoid ABU"), ci=True), "WRONG TARGET")
        self.assertEqual(self.source("14047d610", "// address: 0x14047d610\n// name: Other\n#include \"core.h\"\n"
                                     "bool Other(uint8* p) { return ((bool*)p)[0x60]; }\n", ci=True), "WRONG TARGET")

    def test_own_globals_are_refused(self):
        self.assertEqual(self.check(CALLS, ("\nvoid ABU", "\nint32 counter;\nvoid ABU"),
                                    ("(CurrentLevel);", "(counter);"), ci=True), "DIFFERENT")
        r = dds.wrong_names({1: {"name": "A"}}, 1, "B", {})
        self.assertTrue(r)

    def test_shared_headers_are_checked_too(self):
        self.assertEqual(dds.lint_headers(), [])
        old = dds.SRC
        with tempfile.TemporaryDirectory() as tmp:
            dds.SRC = Path(tmp)
            try:
                for trick in ("#pragma optimize(\"\", off)", "#define float double"):
                    f = Path(tmp) / "include" / "methods" / "A.h"
                    f.parent.mkdir(parents=True, exist_ok=True)
                    f.write_text(trick, "utf-8")
                    self.assertTrue(dds.lint_headers(), trick)
            finally:
                dds.SRC = old

    def test_refused_tricks(self):
        for trick in ("__asm { ret }", "#pragma optimize(\"\", off)", "int uVar1;", "#include \"C:/x/y.h\"",
                      "class UDayConditionsLogger_UE { int x; };", "__declspec(allocate(\".text\")) int x;"):
            self.assertEqual(self.check(SIMPLE, ("int32 U", trick + "\nint32 U"), ci=True), "REFUSED", trick)

    def test_tricks_in_every_spelling(self):
        for trick in ('__declspec(noalias, allocate("x")) int x;', '__declspec( naked ) void f();',
                      '__declspec\n(\n/* a */ naked\n) void f();', '_declspec(code_seg(".x")) void f();',
                      '__declspec(/*)*/ allocate("x")) int x;', '__decl\\\nspec(naked) void f();',
                      '%:pragma optimize("", on)', '#prag\\\nma optimize("", on)', '# /* a */ pragma optimize("", on)',
                      '_Pragma("optimize(\\"\\", on)")', '__pragma(optimize("", on))',
                      '#define P __prag##ma\nP(optimize("", on))', '%:define A 1', '#undef A',
                      '__declspec(_CRT_CONCATENATE(na, ked)) void f();',
                      'int a = 1\'000; __declspec(naked) void f(); char b = \'b\';',
                      'const char* a = "/*";\n#pragma optimize("", on)\nconst char* b = "*/";',
                      'const char* a = "//"; __pragma(optimize("", on))',
                      'const char* a = R"(")"; __pragma(optimize("", on))'):
            self.assertTrue(dds.lint(trick), trick)

    def test_ordinary_code_is_not_refused(self):
        for fine in ("int allocate; int naked; int local_a; int code_seg;", 'const char* u = "http://a/b";',
                     "// see https://example.com/a", "__declspec(align(16)) int x;", "#pragma pack(push, 1)",
                     "#pragma  once", "int a = 1'000'000; char c = '\"';", 'const char* s = "#define (";'):
            self.assertEqual(dds.lint(fine), [], fine)

    def test_warnings_are_kept_and_do_not_fail(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{SIMPLE}.cpp"
            f.write_text((dds.SRC / "game" / f"{SIMPLE}.cpp").read_text("utf-8")
                         + "\nstatic inline int unused_warning(double d) { return d; }\n", "utf-8")
            r = dds.check_file(f, dds.functions())
        self.assertEqual(r.status, "MATCH")
        self.assertIn("warning C4244", " ".join(r.warnings))
        out = io.StringIO()
        with mock.patch.object(dds, "find_source", return_value=f), mock.patch.object(dds, "load_game"), \
                mock.patch.object(dds, "check_file", return_value=r), redirect_stdout(out):
            self.assertEqual(dds.cmd_check(mock.Mock()), 0)
        self.assertEqual(out.getvalue().splitlines(), ["MATCH", *r.warnings])

    def test_next_does_not_claim_solved(self):
        out = io.StringIO()
        with redirect_stdout(out):
            dds.cmd_next(mock.Mock(min=0, max=1 << 30, count=1))
        self.assertIn("5 have a file", out.getvalue())
        self.assertNotIn("solved", out.getvalue())

    def test_worked_out_size(self):
        size = lambda hexes: dds.worked_out_size(bytes.fromhex(hexes), 0x1000)
        self.assertEqual(size("31c0 c3 cccc"), 3)
        self.assertEqual(size("85c9 7401 c3 31c0 c3 cc"), 8)          # a ret that a branch goes past
        self.assertEqual(size("ffe0 cccc"), 2)                        # indirect tail call
        self.assertEqual(size("e900100000 cccc"), 5)                  # tail call far away
        self.assertEqual(size("eb02 ffc0 85c0 75fa c3 cc"), 9)        # loop entered in the middle
        self.assertIsNone(size("9090"))
        self.assertIsNone(size("cccc"))

    @unittest.skipUnless(GAME, "needs the game")
    def test_show_small_engine_function(self):
        out = io.StringIO()
        with redirect_stdout(out):
            dds.cmd_show(mock.Mock(addr=0x140748810, callers=False))
        self.assertIn("worked out", out.getvalue())
        with self.assertRaisesRegex(SystemExit, "middle of the function at 0x14047b0d0"):
            dds.cmd_show(mock.Mock(addr=0x14047b0d1, callers=False))

    @unittest.skipUnless(GAME, "needs the game")
    def test_instructions_are_counted(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{SIMPLE}.cpp"
            f.write_text((dds.SRC / "game" / f"{SIMPLE}.cpp").read_text("utf-8").replace(" * ", " + "), "utf-8")
            r = dds.check_file(f, dds.functions(), GAME)
        self.assertRegex(r.detail, r"\d+ of \d+ instructions match")

    def test_file_must_name_its_function(self):
        self.assertEqual(self.check(SIMPLE, ("GetValuesLength\n", "Other\n"), ci=True), "BAD FILE")
        self.assertEqual(self.check(SIMPLE, ("0x14047b0d0", "0x14047d610"), ci=True), "BAD FILE")

    @unittest.skipUnless(GAME, "needs the game")
    def test_right_answers_match_the_game(self):
        for addr in (CALLS, CONSTANT, SIMPLE):
            self.assertEqual(self.check(addr), "MATCH")

    @unittest.skipUnless(GAME, "needs the game")
    def test_wrong_call_target(self):
        self.assertEqual(self.check(CALLS, ("0x1404848c0", "0x1404848c1")), "WRONG TARGET")

    @unittest.skipUnless(GAME, "needs the game")
    def test_wrong_constant(self):
        self.assertEqual(self.check(CONSTANT, ("60.0f", "61.0f")), "WRONG TARGET")

    @unittest.skipUnless(GAME, "needs the game")
    def test_function_list_belongs_to_this_game(self):
        for va, r in dds.functions().items():
            code = GAME.read(va, int(r["size"]))
            self.assertEqual(dds.masked_hash(code, dds.address_fields(code, va)), r["sha256"], hex(va))


if __name__ == "__main__":
    unittest.main()