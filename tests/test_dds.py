"""The checker must accept right answers and refuse everything else.

  python -m unittest discover -s tests
"""
import io
import json
import re
import shutil
import struct
import subprocess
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
    def check(self, addr, *swaps, ci=False, explain=False):
        text = (dds.SRC / "game" / f"{addr}.cpp").read_text("utf-8")
        for old, new in swaps:
            self.assertIn(old, text)
            text = text.replace(old, new)
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{addr}.cpp"
            f.write_text(text, "utf-8")
            return dds.check_file(f, dds.functions(), None if ci else GAME, explain=explain).status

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

    def test_describe_returns_full_wide_string(self):
        long = "B" * 120
        raw = long.encode("utf-16le") + b"\0\0"
        class G:
            def read(self, va, size):
                return raw[:size]
        self.assertEqual(dds.describe(G(), {}, 0x1000), json.dumps(long))

    def test_fetch_json_falls_back_to_gh(self):
        def fake_run(cmd, **kw):
            self.assertEqual(cmd[:2], ["gh", "api"])
            return mock.Mock(returncode=0, stdout='[{"number": 1, "title": "x"}]')
        with mock.patch("urllib.request.urlopen", side_effect=OSError("no net")):
            with mock.patch("shutil.which", return_value="gh"):
                with mock.patch("subprocess.run", side_effect=fake_run):
                    out = dds.fetch_json("https://api.github.com/repos/x/y/pulls?state=open")
        self.assertEqual(out, [{"number": 1, "title": "x"}])

    def test_jump_table_match_and_wrong_entry_rejected(self):
        # solved jump-table function must match without the game
        r = dds.check_file(dds.SRC / "game" / "140477e60.cpp", dds.functions(), None)
        self.assertEqual(r.status, "MATCH")
        # wrong table target: swap two cases so the jump table points to the wrong places
        self.assertEqual(self.check("140477e60",
            ("case 0:\n        return dfcRangeMin.Data[difficultyLevel];\n    case 1:\n        return dfcRangeMax.Data[difficultyLevel];",
             "case 0:\n        return dfcRangeMax.Data[difficultyLevel];\n    case 1:\n        return dfcRangeMin.Data[difficultyLevel];"),
            ci=True), "DIFFERENT")

    @unittest.skipUnless(GAME, "needs the game")
    def test_every_jump_table_entry_counts(self):
        va, src = 0x140477e60, dds.SRC / "game" / "140477e60.cpp"
        funcs = dds.functions()
        code = GAME.read(va, int(funcs[va]["size"]))
        table = dds.jump_table_entries(code, va)
        self.assertEqual(len(table), 14)
        self.assertEqual(sum("(table)" in x for x in dds.show_lines(GAME, funcs, code, va)), 14)

        class Changed:
            secs = GAME.secs

            def read(self, at, size):
                return bytes(changed) if at == va and size == len(code) else GAME.read(at, size)
        for off, target in table.items():
            other = next(t for t in table.values() if t != target)
            changed = bytearray(code)
            changed[off:off + 4] = (other - dds.BASE).to_bytes(4, "little")
            self.assertEqual(dds.check_file(src, funcs, Changed()).status, "WRONG TARGET", hex(off))
        self.assertEqual(self.check("140477e60", ("    default:", "    case 14:\n        return currentTime;\n    default:")),
                         "DIFFERENT")

    @unittest.skipUnless(GAME, "needs the game")
    def test_stack_guard_addresses(self):
        cookie, check = dds.RUNTIME["__security_cookie"], dds.RUNTIME["__security_check_cookie"]
        self.assertEqual(GAME.read(cookie, 8), (0x2B992DDFA232).to_bytes(8, "little"))  # Microsoft's start value
        self.assertEqual(dds.address_fields(GAME.read(check, 8), check), {3: cookie})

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

    def test_known_fields_cannot_be_hidden_in_comments(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import review_pr
        # Its own text: people split the unknown_ blocks of the real headers as they name fields.
        field, gap = "    int32 iDay;  // 0x33c", "    uint8 unknown_340[0x18];  // 0x340"
        old = f"class A {{\npublic:\n{field}\n{gap}\n}};\n"
        good = old.replace(gap, "    int32 extraDays;  // 0x340\n    uint8 unknown_344[0x14];")
        self.assertEqual(review_pr.lost_lines(old, good), [])
        for new in (old.replace(field, "/*\n" + field + "\n*/\n    float iDay;"), old.replace(field, ""),
                    old.replace(field, "//" + field)):
            self.assertTrue(review_pr.lost_lines(old, new))

    def test_shared_headers_hold_only_fields_and_declarations(self):
        self.assertEqual(dds.lint_headers(), [])
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "src"
            shutil.copytree(dds.SRC, src)
            types, methods = (src / "include" / d / "ATimeProfile.h" for d in ("types", "methods"))
            field = next(x for x in types.read_text("utf-8").splitlines() if "int32 iDay;" in x)
            with mock.patch.object(dds, "SRC", src):
                for path, old, new in ((types, field, "struct Old {\n" + field + "\n};\nfloat iDay;"),
                                       (types, field, "typedef float int32;\n" + field),
                                       (methods, "// Methods", "typedef float int32;\n// Methods"),
                                       (types, field, "enum uint8 : signed char;\n" + field),
                                       (methods, "// Methods", "void Reset() {}\n// Methods"),
                                       (methods, "// Methods", "int32 GetDay() { return iHour; }\n// Methods")):
                    before = path.read_text("utf-8")
                    path.write_text(before.replace(old, new, 1), "utf-8")
                    self.assertTrue(dds.lint_headers(), new)
                    path.write_text(before, "utf-8")
                methods.write_text(methods.read_text("utf-8") + "    int32 GetDay(int32 a,\n                 int32 b);\n", "utf-8")
                self.assertEqual(dds.lint_headers(), [])
                methods.write_text(methods.read_text("utf-8") + "class UOther;\n// using { this }\n"
                                   "    void SetSpot(FVector spot = {}, const char* mark = \"{\");\n", "utf-8")
                self.assertEqual(dds.lint_headers(), [])

    def test_known_basic_types_keep_their_meaning(self):
        for trick in ("struct Shadow { typedef float int32; };", "struct FVector { int X; };",
                      "struct Shadow { enum uint8 : signed char; };"):
            self.assertEqual(self.check(SIMPLE, ("int32 U", trick + "\nint32 U"), ci=True), "REFUSED", trick)

    def test_one_name_and_address(self):
        self.assertEqual(self.check(SIMPLE, ("// name:", "// name: Wrong\n// name:"), ci=True), "BAD FILE")
        self.assertEqual(self.check(SIMPLE, ("// name:", "// address: 0x14047d610\n// name:"), ci=True), "BAD FILE")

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
        with mock.patch.object(dds, "open_pr_addresses", return_value=(set(), None)):
            with redirect_stdout(out):
                dds.cmd_next(mock.Mock(min=0, max=1 << 30, count=1, closest=False))
        funcs = dds.functions()
        have = sum(funcs.get(int(p.stem, 16), {}).get("kind") == "game" for p in dds.solved_files())
        self.assertIn(f"\n{have} have a file", out.getvalue())
        self.assertNotIn("solved", out.getvalue())

    def run_next(self, **fetch):
        """What 'next' prints for three made-up functions when GitHub answers as told."""
        funcs = {va: {"address": hex(va), "size": "10", "name": "", "kind": "game"} for va in (0x100, 0x200, 0x300)}
        out = io.StringIO()
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                mock.patch.object(dds, "fetch_json", **fetch), redirect_stdout(out):
            dds.cmd_next(mock.Mock(min=0, max=100, count=8, closest=False))
        return out.getvalue()

    def test_next_skips_open_pull_requests(self):
        def fake(url):
            if "?state=open" in url:
                return [{"number": 7, "title": "EVIL <script> 0x200 and 0xDEAD http://bad.example"}]
            return [{"filename": "src/game/100.cpp", "patch": "SECRET"}, {"filename": "src/game/300.cpp.bak"},
                    {"filename": "README.md"}]

        text = self.run_next(side_effect=fake)
        self.assertNotIn("0x100 ", text)
        self.assertNotIn("0x200 ", text)
        self.assertIn("0x300 ", text)
        self.assertIn("2 skipped because they are in open pull requests", text)
        self.assertNotIn("could not check", text)
        for bad in ("EVIL", "script", "bad.example", "SECRET", "README", "DEAD", "dead"):
            self.assertNotIn(bad, text)

    def test_next_says_when_nothing_could_be_checked(self):
        for fetch in ({"side_effect": OSError("no net")}, {"return_value": {"message": "rate limit"}}):
            text = self.run_next(**fetch)
            self.assertIn("could not check open pull requests", text)
            self.assertIn("0x100 ", text)
            self.assertNotIn("skipped", text)

    def test_long_answers_are_read_whole(self):
        pulls = [{"number": n, "title": "x", "body": "b" * 17000} for n in range(1, 101)]
        pulls[-1]["title"] = "solve 0x200"
        files = [{"filename": f"notes/{n}.md", "patch": "+" * 5000} for n in range(98)]
        files.append({"filename": "src/game/100.cpp", "patch": "+" * 5000})

        def urlopen(req, timeout):
            data = json.dumps(pulls if "?state=open" in req.full_url else files).encode()
            self.assertGreater(len(data), 400_000)
            return io.BytesIO(data)

        with mock.patch.object(dds.urllib.request, "urlopen", urlopen):
            found, problem = dds.open_pr_addresses({0x100: {}, 0x200: {}})
        self.assertEqual(found, {0x100, 0x200})
        self.assertEqual(problem, "could not check all open pull requests")  # only 30 file lists are read

    def test_next_says_when_not_all_were_checked(self):
        one = {"filename": "src/game/100.cpp"}
        many = [{"number": n, "title": "x"} for n in range(1, 32)]
        many[-1]["title"] = "solve 0x200"  # past the limit: its title is still used
        cases = {
            "more pull requests than are read": (many, {1: [one]}),
            "a full page of files": ([{"number": 1, "title": "0x200"}], {1: [one] * 100}),
            "one file list fails": ([{"number": 1, "title": "0x200"}, {"number": 2, "title": "x"},
                                     {"number": 3, "title": "x"}], {1: OSError("no"), 3: [one]}),
            "a strange number": ([{"number": "../x", "title": "0x200"}, {"number": 3, "title": "x"}], {3: [one]}),
        }
        for case, (pulls, files) in cases.items():
            with self.subTest(case):
                def fake(url):
                    if "?state=open" in url:
                        return pulls
                    answer = files.get(int(url.split("/")[-2]), [])
                    if isinstance(answer, Exception):
                        raise answer
                    return answer

                text = self.run_next(side_effect=fake)
                self.assertEqual(text.count("could not check all open pull requests"), 1)
                self.assertNotIn("0x100 ", text)
                self.assertNotIn("0x200 ", text)
                self.assertIn("0x300 ", text)

    def test_class_lists_functions(self):
        funcs = {va: {"size": "10", "name": name, "kind": kind} for va, name, kind in (
            (0x300, "AThing::b", "game"), (0x100, "AThing::a", "game"), (0x200, "AThing::execa", "glue"),
            (0x400, "AOther::c", "game"))}
        out = io.StringIO()
        a = mock.Mock()
        a.name = "athing"
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "solved_files", return_value=[Path("300.cpp")]), redirect_stdout(out):
            dds.cmd_class(a)
        self.assertEqual(out.getvalue().splitlines(), [
            "0x100     10 bytes  no file  AThing::a",
            "0x300     10 bytes  file     AThing::b",
            "",
            "2 functions, 1 have a file (verify says which match); 1 generated ones left out"])

    def test_name_without_colons_is_no_class(self):
        a = mock.Mock()
        a.name = "Z_Construct_GetNextSingletonData"
        with self.assertRaises(SystemExit) as e:
            dds.cmd_class(a)
        self.assertIn("no class", str(e.exception))

    def test_class_unknown_suggests_similar(self):
        a = mock.Mock()
        a.name = "ATimeProfil"
        with self.assertRaises(SystemExit) as e:
            dds.cmd_class(a)
        msg = str(e.exception)
        self.assertIn("no class", msg)
        self.assertIn("similar:", msg)
        self.assertIn("ATimeProfile", msg)

    def test_twins(self):
        funcs = {
            0x100: {"address": "0x100", "size": "10", "sha256": "aaa", "name": "A::f", "kind": "game"},
            0x200: {"address": "0x200", "size": "10", "sha256": "aaa", "name": "A::g", "kind": "game"},
            0x300: {"address": "0x300", "size": "10", "sha256": "aaa", "name": "A::h", "kind": "game"},
            0x400: {"address": "0x400", "size": "10", "sha256": "bbb", "name": "A::i", "kind": "game"},
            0x500: {"address": "0x500", "size": "10", "sha256": "aaa", "name": "A::j", "kind": "glue"},
        }
        with mock.patch.object(dds, "solved_files", return_value=[Path("200.cpp")]):
            t = dds.twins(funcs, 0x100)
        self.assertEqual(t, [0x300])
        out = io.StringIO()
        with mock.patch.object(dds, "solved_files", return_value=[Path("200.cpp")]), redirect_stdout(out):
            dds.print_twins(funcs, 0x100)
        text = out.getvalue()
        self.assertIn("twins with no file yet:", text)
        self.assertIn("0x300", text)
        self.assertNotIn("0x200", text)
        self.assertNotIn("0x400", text)
        self.assertNotIn("0x500", text)
        out = io.StringIO()
        with mock.patch.object(dds, "solved_files", return_value=[]), redirect_stdout(out):
            dds.print_twins(funcs, 0x400)
        self.assertEqual(out.getvalue(), "")

    def test_twins_limit(self):
        funcs = {va: {"address": hex(va), "size": "10", "sha256": "aaa", "name": f"X::f{va}", "kind": "game"}
                 for va in range(0x100, 0x100 + 11 * 0x10, 0x10)}
        with mock.patch.object(dds, "solved_files", return_value=[]):
            t = dds.twins(funcs, 0x100)
        self.assertEqual(len(t), 10)
        out = io.StringIO()
        with mock.patch.object(dds, "solved_files", return_value=[]), redirect_stdout(out):
            dds.print_twins(funcs, 0x100)
        line = out.getvalue().strip()
        self.assertEqual(line.count("0x"), 8)
        self.assertIn("(+2 more)", line)

    def test_check_match_shows_twins(self):
        funcs = {0x100: {"address": "0x100", "size": "10", "sha256": "aaa", "name": "A::f", "kind": "game"},
                 0x200: {"address": "0x200", "size": "10", "sha256": "aaa", "name": "A::g", "kind": "game"}}
        r = dds.Result("MATCH")
        out = io.StringIO()
        with mock.patch.object(dds, "find_source", return_value=Path("fake.cpp")), \
                mock.patch.object(dds, "lint_headers", return_value=[]), \
                mock.patch.object(dds, "attempts_dir", return_value=Path("no-attempts")), \
                mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "load_game"), \
                mock.patch.object(dds, "check_file", return_value=r), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                redirect_stdout(out):
            rc = dds.cmd_check(mock.Mock(addr=0x100))
        self.assertEqual(rc, 0)
        text = out.getvalue()
        self.assertIn("MATCH", text)
        self.assertIn("twins with no file yet:", text)
        self.assertIn("0x200", text)

    def test_check_no_match_no_twins(self):
        funcs = {0x100: {"address": "0x100", "size": "10", "sha256": "aaa", "name": "A::f", "kind": "game"},
                 0x200: {"address": "0x200", "size": "10", "sha256": "aaa", "name": "A::g", "kind": "game"}}
        r = dds.Result("DIFFERENT", "nope")
        out = io.StringIO()
        with mock.patch.object(dds, "find_source", return_value=Path("fake.cpp")), \
                mock.patch.object(dds, "lint_headers", return_value=[]), \
                mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "load_game"), \
                mock.patch.object(dds, "check_file", return_value=r), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                redirect_stdout(out):
            rc = dds.cmd_check(mock.Mock(addr=0x100))
        self.assertEqual(rc, 1)
        self.assertNotIn("twins", out.getvalue())

    def test_check_hides_exact_diff_but_says_how_many_lines(self):
        r = dds.Result("DIFFERENT", "nope")
        r.hints = ["Hints only: estimates."]
        r.lines = ["GAME   +0 a", "YOURS  +0 b", "       +1 c"]
        for full, shown in ((False, False), (True, True)):
            out = io.StringIO()
            with mock.patch.object(dds, "find_source", return_value=Path("fake.cpp")), \
                    mock.patch.object(dds, "lint_headers", return_value=[]), \
                    mock.patch.object(dds, "attempts_dir", return_value=Path("no-attempts")), \
                    mock.patch.object(dds, "functions", return_value={}), \
                    mock.patch.object(dds, "load_game"), \
                    mock.patch.object(dds, "check_file", return_value=r), \
                    redirect_stdout(out):
                rc = dds.cmd_check(mock.Mock(addr=0x100, full=full))
            self.assertEqual(rc, 1)
            text = out.getvalue()
            self.assertIn("Hints only", text)
            if shown:
                self.assertIn("GAME   +0 a", text)
                self.assertNotIn("hidden", text)
            else:
                self.assertIn("3 diff lines hidden; use --full", text)
                self.assertNotIn("GAME   +0 a", text)

    def test_show_prints_twins(self):
        funcs = {0x100: {"address": "0x100", "size": "2", "sha256": "aaa", "name": "A::f", "kind": "game"},
                 0x200: {"address": "0x200", "size": "2", "sha256": "aaa", "name": "A::g", "kind": "game"}}
        game = mock.Mock()
        game.read.return_value = b"\xc3\xcc"
        out = io.StringIO()
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "load_game", return_value=game), \
                mock.patch.object(dds, "show_lines", return_value=["  +000  ret"]), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                redirect_stdout(out):
            dds.cmd_show(mock.Mock(addr=[0x100], callers=False))
        text = out.getvalue()
        self.assertIn("twins with no file yet:", text)
        self.assertIn("0x200", text)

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
            dds.cmd_show(mock.Mock(addr=[0x140748810], callers=False))
        self.assertIn("worked out", out.getvalue())
        with self.assertRaisesRegex(SystemExit, "middle of the function at 0x14047b0d0"):
            dds.cmd_show(mock.Mock(addr=[0x14047b0d1], callers=False))

    @unittest.skipUnless(GAME, "needs the game")
    def test_instructions_are_counted(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{SIMPLE}.cpp"
            f.write_text((dds.SRC / "game" / f"{SIMPLE}.cpp").read_text("utf-8").replace(" * ", " + "), "utf-8")
            r = dds.check_file(f, dds.functions(), GAME)
        self.assertRegex(r.detail, r"\d+ of \d+ instructions match")

    def test_more_hidden_directives(self):
        for trick in ('%:pragma optimize("", on)', '??=pragma optimize("", on)', 'int a<:2:>;', 'int x = 1 ## 2;',
                      '#define DestroyAllUpgrades(x) ProcessForLevel(x)', '#define BODY "body.inc"\n#include BODY',
                      '#if 0\n#endif', '#include "body.inc"', '#include "C:/x.h"', '#include "../core.h"',
                      '#include "stdio.h"', '#include <windows.h>', '#include "types/Nothing.h"',
                      'int a; // x \\\nint b;', 'int a;\0', 'int x = ___MKID(na, ked);', 'int x = __MKID(na, ked);',
                      'const char* a = R"(x)";'):
            self.assertTrue(dds.lint(trick), repr(trick))
        for fine in ('#include <intrin.h>', '#include "core.h"', '#include "types/ATimeProfile.h" // note',
                     '#include "methods/ATimeProfile.h"', "template<class T> void f(TArray<::FName> a);"):
            self.assertEqual(dds.lint(fine), [], fine)

    def test_type_redefinition_in_disguise(self):
        for trick in ("class __declspec(align(4)) UDayConditionsLogger_UE {", "class UDayConditionsLogger_UE final {",
                      "struct alignas(8) UDayConditionsLogger_UE : public Base {", "union UDayConditionsLogger_UE {",
                      "using UDayConditionsLogger_UE = Other;", "typedef Other UDayConditionsLogger_UE;"):
            self.assertTrue(dds.lint(trick), trick)
        self.assertEqual(dds.lint("void f(class UDayConditionsLogger_UE* p) { }\nclass UDayConditionsLogger_UE;"), [])

    def test_shared_headers_get_the_same_rules(self):
        old = dds.SRC
        with tempfile.TemporaryDirectory() as tmp:
            dds.SRC = Path(tmp)
            try:
                for path, content in (("include/methods/A.h", b"int a;\0"), ("include/methods/A.h", b"// a@b.com"),
                                      ("include/methods/A.h", b"// C:\\x"), ("include/methods/A.h", b"\xff"),
                                      ("include/methods/A.h", b'#include "C:/secret.txt"'),
                                      ("include/core.h", dds.CORE_DEFINE.encode() + b"\n#define float double"),
                                      ("include/types/core.h", dds.CORE_DEFINE.encode()),
                                      ("include/intrin.h", b""), ("game/sub/x.cpp", b""), ("x.cpp", b""),
                                      ("game/x.cpp", b"")):
                    f = dds.SRC / path
                    f.parent.mkdir(parents=True, exist_ok=True)
                    f.write_bytes(content)
                    self.assertTrue(dds.lint_headers(), (path, content))
                    f.unlink()
                (dds.SRC / "include" / "core.h").write_bytes(b"\xef\xbb\xbf" + dds.CORE_DEFINE.encode())
                self.assertEqual(dds.lint_headers(), [])
            finally:
                dds.SRC = old

    def simple(self):
        return (dds.SRC / "game" / f"{SIMPLE}.cpp").read_text("utf-8")

    def test_bom_is_fine_and_other_encodings_are_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{SIMPLE}.cpp"
            for content, status in ((b"\xef\xbb\xbf" + self.simple().encode(), "MATCH"),
                                    (self.simple().encode("utf-16"), "BAD FILE"),
                                    (self.simple().encode() + b"// \xff", "BAD FILE")):
                f.write_bytes(content)
                self.assertEqual(dds.check_file(f, dds.functions()).status, status)

    def test_no_other_files_beside_the_source(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "core.h").write_text("#error beside", "utf-8")
            (Path(tmp) / "types").mkdir()
            (Path(tmp) / "types" / "UDayConditionsLogger_UE.h").write_text("#error beside", "utf-8")
            f = Path(tmp) / f"{SIMPLE}.cpp"
            f.write_text(self.simple(), "utf-8")
            self.assertEqual(dds.check_file(f, dds.functions()).status, "MATCH")

    def test_intrinsics_compile(self):
        self.assertEqual(self.check(SIMPLE, ('#include "types/', '#include <intrin.h>\n#include "types/'), ci=True),
                         "MATCH")

    def test_other_functions_must_be_static_inline(self):
        for extra in ("int Unrelated(int a) { return a; }", "inline int H(int a) { return a; }"):
            text = self.simple() + "\n" + extra + "\nint keep = H(1);\n" * extra.startswith("inline")
            self.assertEqual(self.source(SIMPLE, text + "\n", ci=True), "REFUSED", extra)

    def test_inline_constructor_and_destructor_copies(self):
        guard = """struct Guard {
    ABU_UpgradeLineActor* actor;
    Guard(ABU_UpgradeLineActor* a) : actor(a) {}
    ~Guard() { actor->ProcessForLevel(actor->CurrentLevel); }
};
"""
        text = (dds.SRC / "game" / f"{CALLS}.cpp").read_text("utf-8")
        text = text.replace("void ABU", guard + "void ABU").replace(
            "    ProcessForLevel(CurrentLevel);", "    Guard g(this);")
        for ci in ([True, False] if GAME else [True]):
            self.assertEqual(self.source(CALLS, text, ci), "MATCH")
            self.assertEqual(self.source(CALLS, text.replace("// uses:", "// note:"), ci), "WRONG TARGET")
            self.assertEqual(self.source(CALLS, text.replace("actor->CurrentLevel", "0"), ci), "DIFFERENT")
            for member in ("Guard(ABU", "~Guard()"):
                called = text.replace(member, "__declspec(noinline) " + member)
                self.assertEqual(self.source(CALLS, called, ci), "REFUSED")
        if GAME:
            self.assertEqual(self.source(CALLS, text.replace("0x1404848c0", "0x1404848c1")), "WRONG TARGET")
        # A /GS handler is fine; the extra buffer and call still change the target.
        guarded = text.replace("Guard g(this);", "Guard g(this); char buf[64]; extern void Fill(char*); Fill(buf);")
        self.assertEqual(self.source(CALLS, guarded, ci=True), "DIFFERENT")
        with mock.patch.object(dds, "FLAGS", dds.FLAGS + ["/EHsc"]):
            self.assertEqual(self.source(CALLS, text, ci=True), "REFUSED")

    def test_chained_unwind_info_is_not_an_exception_cleanup(self):
        # Registers saved only inside a branch give chained unwind entries, which refer to the function itself.
        guard = """extern int Get(int);
struct Guard {
    int value;
    Guard() : value(Get(0)) {}
    ~Guard() { Get(value); }
};
"""
        body = ("\n    Guard g;\n    if (a > 0) { int x = Get(1), y = Get(2), z = Get(3); "
                "Get(x + y); Get(y + z); Get(z + x); }\n")
        text = f"// address: 0x1404885f0\n// name: Chained\n#include \"core.h\"\n{guard}void Chained(int a)\n{{{body}}}\n"
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / "1404885f0.cpp"
            f.write_text(text, "utf-8")
            ok, out = dds.compile_file(f, Path(tmp) / "a.obj")
            self.assertTrue(ok, out)
            obj = dds.Obj(Path(tmp) / "a.obj")
        self.assertTrue(any(obj.data(n)[0] >> 3 == 4 for n, s in enumerate(obj.secs, 1) if s[1] and s[2]
                            and obj.d[20 + 40 * (n - 1):28 + 40 * (n - 1)].rstrip(b"\0") == b".xdata"))
        self.assertTrue(obj.inline_copies)

    def test_out_of_line_special_members_are_not_inline_copies(self):
        for member in ("Guard", "~Guard"):
            extra = f"\nstruct Guard {{ {member}(); }};\nGuard::{member}() {{}}\n"
            self.assertEqual(self.source(SIMPLE, self.simple() + extra, ci=True), "REFUSED")

    def test_helper_that_is_not_inlined(self):
        text = (dds.SRC / "game" / f"{CALLS}.cpp").read_text("utf-8")
        text = text.replace("// uses:", "// note:").replace(
            "    ProcessForLevel(CurrentLevel);", "    Helper(this, CurrentLevel);").replace(
            "\nvoid ABU", "\nstatic __declspec(noinline) void Helper(ABU_UpgradeLineActor*, int) "
            "{ volatile int x = 0; }\nvoid ABU")
        self.assertEqual(self.source(CALLS, text, ci=True), "WRONG TARGET")
        if GAME:
            self.assertEqual(self.source(CALLS, text), "WRONG TARGET")
        ok = text.replace("__declspec(noinline) void", "inline void").replace("volatile int x = 0;", "").replace(
            "    Helper(this, CurrentLevel);", "    Helper(this, CurrentLevel);\n    this->ProcessForLevel(CurrentLevel);"
        ).replace("// note:", "// uses:")
        self.assertEqual(self.source(CALLS, ok, ci=True), "MATCH")

    def test_uses_lines(self):
        line = "// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0"
        self.assertEqual(self.check(CALLS, (line, "//   uses :   ABU_UpgradeLineActor::ProcessForLevel=0x1404848c0  "),
                                    ci=True), "MATCH")
        self.assertEqual(self.check(CALLS, (line, line + "\n" + line[:-1] + "1"), ci=True), "BAD FILE")
        self.assertEqual(self.check(CALLS, (line, line + "\n// uses: Unused = 0x140000000"), ci=True), "WRONG TARGET")

    def test_verify_refuses_two_names_for_one_address(self):
        results = [dds.Result("MATCH", uses={"A": 1}), dds.Result("MATCH", uses={"B": 1})]
        files = [dds.SRC / "game" / f"{a}.cpp" for a in (SIMPLE, CALLS)]
        out = io.StringIO()
        with mock.patch.object(dds, "solved_files", return_value=files), redirect_stdout(out), \
                mock.patch.object(dds, "attempts_dir", return_value=Path("no-attempts")), \
                mock.patch.object(dds, "check_file", side_effect=lambda p, *_: results[files.index(p)]):
            self.assertEqual(dds.cmd_verify(mock.Mock(ci=True)), 1)
        self.assertIn("0x1 is B here but A elsewhere", out.getvalue())

    def test_verify_compiles_every_type_header(self):
        old = dds.SRC
        with tempfile.TemporaryDirectory() as tmp:
            dds.SRC = Path(tmp)
            try:
                (dds.SRC / "include" / "types").mkdir(parents=True)
                (dds.SRC / "include" / "types" / "Nobody.h").write_text(
                    'class Nobody {\n    int known;\n};\nstatic_assert(sizeof(Nobody) == 8, "layout");', "utf-8")
                out = io.StringIO()
                with redirect_stdout(out):
                    self.assertEqual(dds.cmd_verify(mock.Mock(ci=True)), 1)
                self.assertIn("DOES NOT COMPILE", out.getvalue())
            finally:
                dds.SRC = old

    def test_setup_tests_a_fixed_example(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / "game.exe"
            exe.write_bytes(b"x")
            with mock.patch.object(dds, "LOCAL", Path(tmp)), mock.patch.object(dds, "load_game"), \
                    mock.patch.object(dds, "EXE_SHA", dds.hashlib.sha256(b"x").hexdigest()), \
                    mock.patch.object(dds.subprocess, "run"), mock.patch.dict(sys.modules, get_compiler=mock.Mock()), \
                    mock.patch.object(dds, "solved_files", return_value=[Path("0.cpp")]), \
                    mock.patch.object(dds, "check_file") as check, redirect_stdout(io.StringIO()):
                dds.cmd_setup(mock.Mock(exe=str(exe)))
        self.assertEqual(check.call_args[0][0].name, f"{CONSTANT}.cpp")

    @unittest.skipUnless(GAME, "needs the game")
    def test_constant_behind_a_name_is_refused(self):
        va = int(CONSTANT, 16)
        code = GAME.read(va, int(dds.functions()[va]["size"]))
        fields = dds.address_fields(code, va)
        offset, value = next((o, c) for o, c in dds.constants(GAME, code, va, fields).items() if c.endswith("f"))
        text = (dds.SRC / "game" / f"{CONSTANT}.cpp").read_text("utf-8")
        self.assertIn("1.0f / 60.0f", text)
        text = text.replace("1.0f / 60.0f", "PlayerHealth").replace(
            "#include", f"// uses: PlayerHealth = 0x{fields[offset]:x}\n#include", 1).replace(
            '"types/AWorldTimeAndConditions.h"\n', '"types/AWorldTimeAndConditions.h"\nextern const float PlayerHealth;\n')
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{CONSTANT}.cpp"
            f.write_text(text, "utf-8")
            r = dds.check_file(f, dds.functions(), GAME)
        self.assertEqual(r.status, "WRONG TARGET", r.detail)
        self.assertIn("write the value", r.detail)

    def fake_game(self, va, code, data):
        """A game of one function and the memory it points at."""
        class Fake:
            secs = [(0, 0, 0, 0), (0x1000, 0x200000, 0x1000, 0)]

            def read(self, at, size):
                for start, b in ((va, code), *data):
                    if start <= at and at + size <= start + len(b):
                        return b[at - start:at - start + size]
                return bytes(size)
        return Fake()

    def texts(self, body, at_target):
        """check_file on a function that passes one text to another, against a game holding 'at_target'."""
        va, target, callee = 0x140001000, 0x140002000, 0x140003000
        source = (f"// address: 0x{va:x}\n// name: T\n// uses: Say = 0x{callee:x}\n#include \"core.h\"\n"
                  + body)
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{va:x}.cpp"
            f.write_text(source, "utf-8")
            ok, out = dds.compile_file(f, Path(tmp) / "a.obj")
            self.assertTrue(ok, out)
            obj = dds.Obj(Path(tmp) / "a.obj")
            _, start, sec, _, _ = next(s for s in obj.syms.values() if dds.plain(s[0]) == "T" and s[2] > 0)
            code = bytearray(obj.data(sec)[start:])
            for off, sym, typ in obj.secs[sec - 1][3]:
                to = callee if obj.syms[sym][2] == 0 else target
                code[off:off + 4] = (to - (va + off + typ)).to_bytes(4, "little", signed=True)
            row = {va: {"size": str(len(code)), "name": "", "sha256": ""}}
            game = self.fake_game(va, bytes(code), [(target, at_target)])
            return dds.check_file(f, row, game).status

    def test_texts_must_be_whole(self):
        wide = "extern void Say(const wchar_t*);\nvoid T() { Say(L\"Se\"); }\n"
        narrow = "extern void Say(const char*);\nvoid T() { Say(\"S\"); }\n"
        own = "extern void Say(const wchar_t*);\nstatic const wchar_t t[2] = {L'S', L'e'};\nvoid T() { Say(t); }\n"
        longer = "Second\0".encode("utf-16-le")
        self.assertEqual(self.texts(wide, "Se\0".encode("utf-16-le")), "MATCH")
        self.assertEqual(self.texts(wide, longer), "WRONG TARGET")
        self.assertEqual(self.texts(narrow, b"S\0\0\0\0\0\0\0"), "MATCH")
        self.assertEqual(self.texts(narrow, longer), "WRONG TARGET")
        self.assertEqual(self.texts(own, longer), "WRONG TARGET")

    def test_addresses_behind_a_66_prefix_are_checked(self):
        """capstone gives the wrong size for the address in 'mov word ptr [rip], 1' or 'movdqa xmm0, [rip]'."""
        va, targets = 0x140001000, {"Small": 0x140002000, "From": 0x140002010, "To": 0x140002020}
        text = (f"// address: 0x{va:x}\n// name: T\n"
                + "".join(f"// uses: {n} = 0x{a:x}\n" for n, a in targets.items())
                + "#include <intrin.h>\nextern short Small;\nextern __m128i From, To;\n"
                "void T() { Small = 1; To = From; }\n")
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / f"{va:x}.cpp"
            f.write_text(text, "utf-8")
            ok, out = dds.compile_file(f, Path(tmp) / "a.obj")
            self.assertTrue(ok, out)
            obj = dds.Obj(Path(tmp) / "a.obj")
            _, start, sec, _, _ = next(s for s in obj.syms.values() if dds.plain(s[0]) == "T" and s[2] > 0)
            code = bytearray(obj.data(sec)[start:])
            for off, sym, typ in obj.secs[sec - 1][3]:  # link it, as the game is linked
                add = int.from_bytes(code[off:off + 4], "little", signed=True)
                to = targets[dds.plain(obj.syms[sym][0])] + add
                code[off:off + 4] = (to - (va + off + typ)).to_bytes(4, "little", signed=True)
            code = bytes(code)
            self.assertIn(bytes.fromhex("668905"), code)
            self.assertIn(bytes.fromhex("660f6f05"), code)
            # The fingerprint as tools/make_functions.py makes it.
            funcs = {va: {"size": str(len(code)), "name": "",
                          "sha256": dds.masked_hash(code, dds.address_fields(code, va))}}
            game = self.fake_game(va, code, [])
            for mode in (game, None):
                self.assertEqual(dds.check_file(f, funcs, mode).status, "MATCH")
            for name, address in targets.items():
                f.write_text(text.replace(f"0x{address:x}", f"0x{address + 0x100:x}"), "utf-8")
                self.assertEqual(dds.check_file(f, funcs, game).status, "WRONG TARGET", name)
        # mov word ptr [rip + 0x100], 1: a number follows the address.
        self.assertEqual(dds.address_fields(bytes.fromhex("66c705000100000100"), va), {3: va + 9 + 0x100})

    def test_review_of_a_pull_request(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import review_pr

        def git(*args):
            subprocess.run(["git", "-C", tmp, "-c", "user.name=t", "-c", "user.email=t@localhost", *args],
                           check=True, capture_output=True)

        with tempfile.TemporaryDirectory() as tmp:
            header = Path(tmp) / "src" / "include" / "types" / "A.h"
            solved = Path(tmp) / "src" / "game" / "1.cpp"
            header.parent.mkdir(parents=True)
            solved.parent.mkdir(parents=True)
            header.write_bytes(b"    uint8 unknown_000[0x4];\n    int known;\n")
            solved.write_bytes(b"int a;\n")
            git("init", "-q", "-b", "main")
            git("add", ".")
            git("commit", "-qm", "base")
            git("switch", "-qc", "pr")
            header.write_bytes(b"    uint8 unknown_000[0x4];\n// \0\n")
            solved.write_bytes(b"int flag43c;\n")
            git("commit", "-qam", "pr")
            git("switch", "-q", "main")
            out = io.StringIO()
            with mock.patch.object(review_pr, "ROOT", Path(tmp)), mock.patch.object(review_pr, "REPO", tmp), \
                    mock.patch.dict(review_pr.git.__kwdefaults__, cwd=Path(tmp)), redirect_stdout(out), \
                    mock.patch.object(dds, "SRC", dds.SRC):
                self.assertEqual(review_pr.main("pr"), 1)
        self.assertIn("changes something already known: int known;", out.getvalue())
        self.assertIn("src/game/1.cpp: changes a solved file", out.getvalue())
        self.assertIn("WARNING src/game/1.cpp:1: open name: flag43c", out.getvalue())

    def test_file_must_name_its_function(self):
        self.assertEqual(self.check(SIMPLE, ("GetValuesLength\n", "Other\n"), ci=True), "BAD FILE")
        self.assertEqual(self.check(SIMPLE, ("0x14047b0d0", "0x14047d610"), ci=True), "BAD FILE")

    @unittest.skipUnless(GAME, "needs the game")
    def test_right_answers_match_the_game(self):
        for addr in (CALLS, CONSTANT, SIMPLE):
            self.assertEqual(self.check(addr), "MATCH")

    @unittest.skipUnless(GAME, "needs the game")
    def test_explanation_keeps_exact_verdicts(self):
        funcs = dds.functions()
        for src in dds.solved_files():
            r = dds.check_file(src, funcs, GAME, explain=True)
            self.assertEqual((r.status, r.hints), ("MATCH", []), src.name)
        self.assertEqual(self.check(CALLS, ("0x1404848c0", "0x1404848c1"), explain=True), "WRONG TARGET")
        self.assertEqual(self.check(CONSTANT, ("60.0f", "61.0f"), explain=True), "WRONG TARGET")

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
            jt = dds.jump_table_entries(code, va)
            h = dds.jump_table_hash(code, va, dds.address_fields(code, va), jt)
            self.assertEqual(h, r["sha256"], hex(va))

    def test_range_for_over_tarray(self):
        """'for (const T& x : list)' compiles, and leaves nothing that 'check' would refuse."""
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / "a.cpp"
            f.write_text('#include "core.h"\n'
                         "int32 T(TArray<int32>& a, const TArray<int32>& b)\n"
                         "{\n    int32 n = 0;\n    for (const int32& x : a) n += x;\n"
                         "    for (const int32& x : b) n ^= x;\n    return n;\n}\n", "utf-8")
            ok, out = dds.compile_file(f, Path(tmp) / "a.obj")
            self.assertTrue(ok, out)
            syms = dds.Obj(Path(tmp) / "a.obj").syms.values()
        self.assertEqual([dds.plain(s[0]) for s in syms if s[2] > 0 and s[3] == 0x20 and s[4] == 2], ["T"])

    def test_long_engine_function_is_shown_whole(self):
        plain = bytes([1, 0, 0, 0])

        def chained(begin, end, unwind):  # one unwind code, so two bytes of padding before the parent's entry
            return bytes([0x21, 0, 1, 0, 0, 0, 0, 0]) + dds.struct.pack("<III", begin, end, unwind)

        rows = [(0x2000, 0x2010, 0x3000), (0x2010, 0x2030, 0x3100), (0x2030, 0x2040, 0x3200), (0x2040, 0x2050, 0x3000)]
        memory = {0x1000: b"".join(dds.struct.pack("<III", *r) for r in rows), 0x3000: plain,
                  0x3100: chained(*rows[0]), 0x3200: chained(*rows[1])}

        class Fake:
            pdata = (0x1000, 12 * len(rows))

            def read(self, at, size):
                for start, b in memory.items():
                    if start <= at - dds.BASE < start + len(b):
                        return b[at - dds.BASE - start:][:size]

        size = lambda va: dds.outside(Fake(), {}, dds.BASE + va)
        self.assertEqual(size(0x2000)["size"], 0x40)
        self.assertEqual(size(0x2040)["size"], 0x10)
        self.assertEqual(size(0x2010)["size"], 0x30)
        self.assertIn("a piece of the function at 0x140002000", size(0x2010)["name"])
        with self.assertRaisesRegex(SystemExit, "middle of the function at 0x140002000"):
            size(0x2004)

    def memory(self, blocks):
        """A game holding the given bytes."""
        game = mock.Mock(secs=[(0, 0, 0, 0), (0, 0, 0, 0)])
        game.read.side_effect = lambda at, size: next(
            (b[at - va:at - va + size] for va, b in blocks.items() if va <= at < va + len(b)), bytes(size))
        return game

    def test_callers_of_several_addresses_in_one_scan(self):
        target, engine = 0x140009000, 0x14000a000

        def code(va, before, after, to):
            return before + (to - (va + len(before) + 4 + len(after))).to_bytes(4, "little", signed=True) + after

        blocks = {va: code(va, bytes.fromhex(before), bytes.fromhex(after), to) for va, before, after, to in (
            (0x140001000, "e8", "", target),                # call
            (0x140002000, "833d", "01", target),            # cmp dword [rip], imm8
            (0x140003000, "f605", "01", target),            # test byte [rip], imm8
            (0x140004000, "c705", "01000000", target),      # mov dword [rip], imm32
            (0x140005000, "e8", "", engine),
            (0x140006000, "b8", "", target))}               # mov eax, number: the bytes fit but it is no reference
        funcs = {va: {"address": hex(va), "size": str(len(b)), "name": f"f{va:x}", "kind": "glue"}
                 for va, b in blocks.items()}
        game = self.memory(blocks)
        self.assertEqual(dds.callers(game, funcs, [target, engine]),
                         {target: [0x140001000, 0x140002000, 0x140003000, 0x140004000], engine: [0x140005000]})

        out = io.StringIO()
        with mock.patch.object(dds, "functions", return_value=funcs), mock.patch.object(dds, "load_game", return_value=game), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                mock.patch.object(dds, "callers", wraps=dds.callers) as scan, redirect_stdout(out):
            dds.cmd_show(mock.Mock(addr=[0x140001000, 0x140005000], callers=True))
        self.assertEqual(scan.call_count, 1)
        self.assertEqual(out.getvalue().count("used by:"), 2)
        self.assertIn("0x140005000  5 bytes  f140005000", out.getvalue())

    def test_names_we_chose_are_shown_as_ours(self):
        here, there, known = 0x140001000, 0x140002000, 0x140003000
        call = b"\xe8" + (there - (here + 5)).to_bytes(4, "little", signed=True)
        funcs = {va: {"address": hex(va), "size": "5", "name": name, "kind": "glue"}
                 for va, name in ((here, ""), (there, ""), (known, "A::f"))}
        game = self.memory({here: call, there: call})
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "src"
            (src / "game").mkdir(parents=True)
            (src / "game" / "1.cpp").write_text(
                "// address: 0x1\n// name: Mine\n// uses: Say = 0x140002000\n// uses: A::f = 0x140003000\n", "utf-8")
            with mock.patch.object(dds, "SRC", src), mock.patch.object(dds, "ROOT", Path(tmp)), \
                    mock.patch.object(dds, "functions", return_value=funcs), \
                    mock.patch.object(dds, "load_game", return_value=game), redirect_stdout(io.StringIO()) as out:
                self.assertEqual(dds.chosen_names(funcs), {1: "Mine", there: "Say"})
                dds.cmd_show(mock.Mock(addr=[here], callers=False))
                dds.cmd_new(mock.Mock(addr=here))
                dds.cmd_new(mock.Mock(addr=there))
            caller = (src / "game" / f"{here:x}.cpp").read_text("utf-8")
            own = (src / "game" / f"{there:x}.cpp").read_text("utf-8")
        self.assertIn("; 0x140002000 Say (our name, not the game's)", out.getvalue())
        self.assertIn("// target 0x140002000 Say (our name, not the game's)\n", caller)
        self.assertIn("// name: Say\n// The name is ours", own)
        self.assertEqual(dds.header(own)[:2], (there, "Say"))

    def test_field_finds_known_fields_by_offset(self):
        with tempfile.TemporaryDirectory() as tmp:
            types = Path(tmp) / "include" / "types"
            types.mkdir(parents=True)
            (types / "AOne.h").write_text("class AOne {\n    uint8 unknown_000[0x654];\n"
                                          "    int32 counter;    // 0x654\n};\n", "utf-8")
            (types / "ATwo.h").write_text("class ATwo {\n    uint8 unknown_000[0x700];\n"
                                          "    uint8 set_raw[0x50];  // TSet<int>, 0x700\n};\n", "utf-8")
            with mock.patch.object(dds, "SRC", Path(tmp)):
                def field(offset):
                    with redirect_stdout(io.StringIO()) as out:
                        dds.cmd_field(mock.Mock(offset=offset))
                    return out.getvalue().splitlines()

                self.assertEqual(field(0x654), ["AOne  int32 counter;", "only unknown_ bytes there: ATwo"])
                self.assertEqual(field(0x700), ["ATwo  uint8 set_raw[0x50];  TSet<int>"])
                self.assertEqual(field(0x800), ["no known field starts at 0x800"])


class Attempts(unittest.TestCase):
    """Unfinished files are kept for the next solver, under the same rules, and never counted."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        real = dds.SRC
        shutil.copytree(real / "include", self.root / "src" / "include")
        (self.root / "src" / "game").mkdir()
        shutil.copy(real / "game" / f"{CALLS}.cpp", self.root / "src" / "game")  # one solved function
        self.solved = (real / "game" / f"{SIMPLE}.cpp").read_text("utf-8")
        self.near = self.solved.replace(" * ", " + ")                             # one instruction off
        self.far = self.solved.replace("markupsPerHour * hoursCount", "0")
        self.mine = self.root / "src" / "game" / f"{SIMPLE}.cpp"
        self.kept = self.root / "attempts" / f"{SIMPLE}.cpp"
        patch = mock.patch.object(dds, "SRC", self.root / "src")
        patch.start()
        self.addCleanup(patch.stop)

    def put(self, path, text):
        path.parent.mkdir(exist_ok=True)
        path.write_text(text, "utf-8", newline="\n")

    def run_cmd(self, command, **args):
        out = io.StringIO()
        with redirect_stdout(out):
            code = command(mock.Mock(**args)) or 0
        return code, out.getvalue()

    def save(self, text):
        self.put(self.mine, text)
        return self.run_cmd(dds.cmd_save, addr=int(SIMPLE, 16))

    @unittest.skipUnless(GAME, "needs the game")
    def test_better_replaces_and_worse_does_not(self):
        self.assertEqual(self.save("// attempt: 999 of 999 bytes right\n" + self.far)[0], 0)
        self.assertFalse(self.mine.exists())
        far = self.kept.read_text("utf-8")
        self.assertNotIn("999", far)  # the score is measured, not read
        self.assertRegex(far, r"// name: \S+\n// attempt: \d+ of \d+ bytes right, \d+ of \d+ instructions match\n")
        note = self.root / "attempts" / f"{SIMPLE}.md"
        self.assertTrue(note.is_file())
        templ = note.read_text("utf-8")
        for label in dds.NOTE_LABELS:
            self.assertIn(f"- {label}:", templ)
        self.assertIn("function size", templ)
        self.assertIn("TODO", templ)
        note.write_text(templ + "- tried: a human tried this -> 1 -> 2\n", "utf-8")
        code, out = self.save(self.near)
        self.assertEqual(code, 0)
        self.assertIn("yours is better", out)
        self.assertIn("a human tried this", note.read_text("utf-8"))
        near = self.kept.read_text("utf-8")
        self.assertIn(" + ", near)
        self.assertEqual(near.count("// attempt:"), 1)
        # A made-up score in the old file does not protect it, and does not hurt it.
        for text in (self.far, self.near):
            code, out = self.save("// attempt: 999 of 999 bytes right\n" + text)
            self.assertEqual(code, 1)
            self.assertIn("kept the old attempt", out)
            self.assertEqual(self.kept.read_text("utf-8"), near)
            self.assertTrue(self.mine.exists())
        self.mine.unlink()
        funcs = dds.functions()
        self.assertIn("instructions match", dds.attempt_note(int(SIMPLE, 16), funcs, GAME))
        with mock.patch.object(dds, "ROOT", self.root):
            self.run_cmd(dds.cmd_new, addr=int(SIMPLE, 16))
        self.assertIn(" + ", self.mine.read_text("utf-8"))
        self.assertNotIn("// attempt:", self.mine.read_text("utf-8"))

    @unittest.skipUnless(GAME, "needs the game")
    def test_save_refuses(self):
        for text, why in ((self.solved, "matches"),
                          (self.near + "// C:\\Users\\someone\n", "REFUSED"),
                          (self.near + "// someone@example.com\n", "REFUSED"),
                          (self.near + "#define A 1\n", "REFUSED"),
                          (self.near.replace("hoursCount;", "nothing;"), "DOES NOT COMPILE")):
            with self.assertRaisesRegex(SystemExit, why):
                self.save(text)
            self.assertTrue(self.mine.exists())
            self.assertFalse(self.kept.exists())

    def test_attempts_are_checked_but_not_counted(self):
        _, before = self.run_cmd(dds.cmd_verify, ci=True)
        self.assertIn("1 of ", before)
        for text, says in ((self.near, ""),
                           (self.solved, "the code bytes match"),
                           (self.near.replace("hoursCount;", "nothing;"), "stale"),
                           (self.near.replace('#include "types/', '#include "types/Gone'), "stale")):
            self.put(self.kept, text)
            code, out = self.run_cmd(dds.cmd_verify, ci=True)
            self.assertEqual(code, 0, out)
            self.assertIn(says, out)
            self.assertEqual(out.splitlines()[-1], before.splitlines()[-1])
        leftover = self.root / "attempts" / f"{CALLS}.cpp"
        shutil.copy(self.root / "src" / "game" / f"{CALLS}.cpp", leftover)
        code, out = self.run_cmd(dds.cmd_verify, ci=True)
        self.assertEqual(code, 0, out)
        self.assertIn(f"attempts/{CALLS}.cpp: this function is solved now; delete", out)

    def test_attempts_follow_the_same_rules(self):
        for name, text in ((f"{SIMPLE}.cpp", self.near + "// C:\\x\n"),
                           (f"{SIMPLE}.cpp", self.near + "// someone@example.com\n"),
                           (f"{SIMPLE}.cpp", self.near + "__asm { ret }\n"),
                           (f"{SIMPLE}.cpp", self.near + f'#include "../../attempts/{SIMPLE}.cpp"\n'),
                           (f"{CALLS}.cpp", self.near), ("notes.txt", ""), ("sub/1.cpp", "")):
            path = self.root / "attempts" / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, "utf-8")
            code, out = self.run_cmd(dds.cmd_verify, ci=True)
            self.assertEqual(code, 1, (name, text))
            self.assertIn("nothing was compiled", out)
            path.unlink()
        self.assertTrue(dds.lint(f'#include "../../attempts/{SIMPLE}.cpp"'))

    @unittest.skipUnless(GAME, "needs the game")
    def test_review_of_attempts(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import review_pr

        def git(*args):
            subprocess.run(["git", "-C", str(self.root), "-c", "user.name=t", "-c", "user.email=t@localhost", *args],
                           check=True, capture_output=True)

        def review(change):
            git("switch", "-qC", "pr", "main")
            change()
            git("add", "-A")
            git("commit", "-qm", "pr")
            git("switch", "-q", "main")
            out = io.StringIO()
            with mock.patch.object(review_pr, "ROOT", self.root), \
                    mock.patch.object(review_pr, "REPO", str(self.root)), \
                    mock.patch.dict(review_pr.git.__kwdefaults__, cwd=self.root), redirect_stdout(out):
                return review_pr.main("pr"), out.getvalue()

        def merged(change):
            code, out = review(change)
            self.assertEqual(code, 0, out)
            git("merge", "-q", "--ff-only", "pr")

        note = self.root / "attempts" / f"{SIMPLE}.md"
        def note_text(trial):
            return (f"# 0x{int(SIMPLE, 16):x} GetValuesLength\n- revision: abc\n"
                    "- best clean score: 1 of 2 bytes right, 1 of 1 instructions match; function size 2 bytes\n"
                    "- function: returns a length.\n- certain: the expression.\n- guessed: none\n"
                    "- differences: DIFFERENT\n- real cause: wrong order\n"
                    "- calls that differ: none found\n- declaration conflicts: none found\n"
                    f"- tried: {trial} -> 1/1 -> 1/1\n- next: try again\n- related: none known\n")
        def change_attempt(text, trial):
            self.put(self.kept, text)
            if note.exists():
                note.write_text(note.read_text("utf-8") + f"- tried: {trial} -> 1/1 -> 1/1\n", "utf-8")
            else:
                note.write_text(note_text(trial), "utf-8")

        git("init", "-q", "-b", "main")
        git("add", "-A")
        git("commit", "-qm", "base")
        code, out = review(lambda: self.put(self.kept, self.far))  # no note
        self.assertEqual(code, 1, out)
        self.assertIn("missing required handover note", out)
        merged(lambda: change_attempt(self.far, "first"))     # adds attempt and note
        # Updating the attempt without updating the note fails.
        def stale_note():
            self.put(self.kept, self.near)
        code, out = review(stale_note)
        self.assertEqual(code, 1, out)
        self.assertIn("not updated", out)
        merged(lambda: change_attempt(self.near, "second"))   # improves
        for change, why in ((lambda: change_attempt(self.far, "third"), "not closer"),
                            (lambda: change_attempt(self.solved, "fourth"), "not a usable attempt"),
                            (self.kept.unlink, "not solved")):
            code, out = review(change)
            self.assertEqual(code, 1, out)
            self.assertIn(why, out)

        def solve():
            self.kept.unlink()
            note.unlink()
            self.put(self.mine, self.solved)

        merged(solve)


class Symbols(unittest.TestCase):
    """Solved files must also fit together: a caller has to ask for the very symbol the other file defines."""

    CTOR, SUBSTANCE = "14045e5d0", "14045ddf0"      # a function and one of its callers
    COPY, EFFECTS = "140466a60", "1404796d0"        # a function called eleven times by the other

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root, self.real = Path(tmp.name), dds.SRC
        shutil.copytree(self.real / "include", self.root / "src" / "include")
        (self.root / "src" / "game").mkdir()
        patch = mock.patch.object(dds, "SRC", self.root / "src")
        patch.start()
        self.addCleanup(patch.stop)

    def put(self, addr, *swaps, folder="src/game"):
        text = (self.real / "game" / f"{addr}.cpp").read_text("utf-8")
        for old, new in swaps:
            self.assertIn(old, text)
            text = text.replace(old, new)
        path = self.root / folder / f"{addr}.cpp"
        path.parent.mkdir(exist_ok=True)
        path.write_text(text, "utf-8", newline="\n")
        return path

    def verify(self):
        """(exit code, output) of 'verify --ci', which must say the same as 'verify' where the game is there."""
        said = []
        for ci in ([True, False] if GAME else [True]):
            out = io.StringIO()
            with redirect_stdout(out):
                code = dds.cmd_verify(mock.Mock(ci=ci))
            said.append((code, out.getvalue()))
        # What it says about attempts is worded differently with the game.
        self.assertEqual(*[(code, re.sub(r"(?m)^attempts/.*\n", "", out)) for code, out in (said[0], said[-1])])
        return said[0]

    def refused(self, target, *callers):
        """The files still match one by one, but not together."""
        code, out = self.verify()
        self.assertEqual(code, 1, out)
        self.assertIn(f"{len(callers) + 1} of ", out)
        self.assertIn(f"; {len(callers)} problems", out)
        self.assertEqual([x.split(" is ")[0] for x in out.splitlines() if " is ?" in x],
                         [f"{c}.cpp: 0x{target}" for c in callers])
        return out

    def test_the_same_declaration_is_fine(self):
        for addr in (self.CTOR, self.SUBSTANCE, self.COPY, self.EFFECTS):
            self.put(addr)
        code, out = self.verify()
        self.assertEqual(code, 0, out)
        self.assertIn("4 of ", out)

    def test_another_return_type_in_several_callers(self):
        self.put(self.CTOR)
        for caller in ("14045de50", self.SUBSTANCE):
            self.put(caller, ("AActiveSubstance* AActiveSubstance_Constructor(", "void AActiveSubstance_Constructor("))
        out = self.refused(self.CTOR, self.SUBSTANCE, "14045de50")
        self.assertIn("14045ddf0.cpp: 0x14045e5d0 is ?AActiveSubstance_Constructor@@YAPEAVAActiveSubstance@@PEAV1@@Z in 14045e5d0.cpp\n"
                      "  but ?AActiveSubstance_Constructor@@YAXPEAVAActiveSubstance@@@Z here, at +a\n", out)
        self.assertIn("2 caller/target pairs at 2 places", out)

    def test_pointer_instead_of_reference(self):
        self.put("1404659d0")
        self.put("1404660f0", ("FreeUpgradeList(TArray<FTS_ConnectionWorkUpgrade>& list)",
                               "FreeUpgradeList(TArray<FTS_ConnectionWorkUpgrade>* list)"),
                 ("FreeUpgradeList(manager->", "FreeUpgradeList(&manager->"))
        self.refused("1404659d0", "1404660f0")

    def test_missing_const(self):
        self.put("140466800")
        self.put("14047ad80", ("to, const FIntSet* from", "to, FIntSet* from"),
                 ("reinterpret_cast<const FIntSet*>(in.W", "(FIntSet*)(in.W"))
        self.refused("140466800", "14047ad80")

    def test_every_place_is_listed_once(self):
        self.put(self.COPY)
        self.put(self.EFFECTS, ("FTriggeredEffectSet* sub_140466a60(", "void sub_140466a60("))
        out = self.refused(self.COPY, self.EFFECTS)
        self.assertIn("here, at +4d, +61, +75, +89, +9d, +b1, +c5, +d9, +ed, +101, +115\n", out)
        self.assertIn("1 caller/target pairs at 11 places", out)

    def test_callers_are_checked_again_when_the_target_is_solved(self):
        self.put(self.SUBSTANCE, ("AActiveSubstance* AActiveSubstance_Constructor(", "void AActiveSubstance_Constructor("))
        self.assertEqual(self.verify()[0], 0)  # nothing to compare with yet
        self.put(self.CTOR)
        self.refused(self.CTOR, self.SUBSTANCE)

    def test_attempts_are_no_part_of_it(self):
        wrong = ("AActiveSubstance* AActiveSubstance_Constructor(", "void AActiveSubstance_Constructor(")
        self.put(self.CTOR)
        self.put(self.SUBSTANCE, wrong, folder="attempts")
        self.assertEqual(self.verify()[0], 0)
        (self.root / "attempts" / f"{self.SUBSTANCE}.cpp").unlink()
        (self.root / "src" / "game" / f"{self.CTOR}.cpp").unlink()
        self.put(self.CTOR, folder="attempts")
        self.put(self.SUBSTANCE, wrong)
        self.assertEqual(self.verify()[0], 0)

    def test_a_file_that_fails_defines_nothing(self):
        self.put(self.CTOR, ("0.85f", "0.85f + self->pruityDebug"))
        self.put(self.SUBSTANCE, ("AActiveSubstance* AActiveSubstance_Constructor(", "void AActiveSubstance_Constructor("))
        out = io.StringIO()
        with redirect_stdout(out):
            self.assertEqual(dds.cmd_verify(mock.Mock(ci=True)), 1)
        out = out.getvalue()
        self.assertIn("game/14045e5d0.cpp: DIFFERENT", out)
        self.assertIn("; 1 problems", out)

    def test_what_is_recorded(self):
        funcs = dds.functions()
        r = dds.check_file(self.put(self.SUBSTANCE), funcs)
        self.assertEqual(r.symbol, ("?AAS_Alkaloid_Constructor@@YAPEAVAAS_Alkaloid@@PEAV1@@Z", 2))
        self.assertIn((0xa, "?AActiveSubstance_Constructor@@YAPEAVAActiveSubstance@@PEAV1@@Z", 0x14045e5d0), r.refs)
        # A jump table and the /GS cookie are the compiler's own business; a text or constant is not external.
        r = dds.check_file(self.put(self.EFFECTS), funcs)
        self.assertEqual({t for _, _, t in r.refs}, {0x140466a60, 0x140467110, 0x140246e60, 0x140245dd0, 0x1404ec100})
        path = self.root / "src" / "game" / "140499230.cpp"
        path.write_text(RECURSIVE, "utf-8")
        r = dds.check_file(path, funcs)
        self.assertEqual((r.status, r.refs), ("MATCH", []))
        self.assertEqual(dds.symbol_problems([(path, r)]), ([], ""))

    @staticmethod
    def match(symbol, *refs, linkage=2):
        return dds.Result("MATCH", symbol=(symbol, linkage), refs=refs)

    def test_external_function_and_data_conflicts(self):
        self.put("14045ddf0")
        self.put("14045de50", ("void* obj, uint8 flag", "void* obj, int32 flag"),
                 ("extern void* VTable_141fa1968[];", "extern char VTable_141fa1968[];"))
        code, out = self.verify()
        self.assertEqual(code, 1, out)
        self.assertIn("0x141192150: conflicting external declarations", out)
        self.assertIn("0x141fa1968: conflicting external declarations", out)
        self.assertIn("; 2 problems", out)

    def test_external_sites_until_a_provider_arrives(self):
        callers = [(Path("20.cpp"), self.match("a", (12, "f", 16), (4, "f", 16))),
                   (Path("30.cpp"), self.match("b", (8, "f", 16)))]
        self.assertEqual(dds.symbol_problems(callers), ([], ""))
        callers.append((Path("40.cpp"), self.match("c", (2, "g", 16))))
        expected = ["0x10: conflicting external declarations\n  f in 20.cpp: +4, +c; 30.cpp: +8\n  g in 40.cpp: +2"]
        for order in (callers, callers[::-1]):
            self.assertEqual(dds.symbol_problems(order)[0], expected)
        out, _ = dds.symbol_problems(callers + [(Path("10.cpp"), self.match("f"))])
        self.assertEqual(out, ["40.cpp: 0x10 is f in 10.cpp\n  but g here, at +2"])

    def test_coff_does_not_describe_struct_bodies(self):
        symbols = []
        for fields in ("int value;", "int padding; int value;"):
            src = self.root / "example.cpp"
            src.write_text(f"struct Item {{ {fields} }};\nint Get(Item* p) {{ return p->value; }}\n", "utf-8")
            obj = src.with_suffix(".obj")
            ok, out = dds.compile_file(src, obj)
            self.assertTrue(ok, out)
            symbols.append(next(s[0] for s in dds.Obj(obj).syms.values() if dds.plain(s[0]) == "Get"))
        self.assertEqual(symbols[0], symbols[1])

    def test_only_one_file_may_define_a_symbol(self):
        caller = (Path("30.cpp"), self.match("c", (4, "f", 0x10)))
        for second in (Path("b/10.cpp"), Path("20.cpp")):
            out, _ = dds.symbol_problems([caller, (Path("a/10.cpp"), self.match("f")), (second, self.match("f"))])
            self.assertIn(f"{second.name}: f is also defined by 10.cpp", out)
        # Even if one of the two is the right one, it is not clear which the caller gets.
        out, summary = dds.symbol_problems([caller, (Path("a/10.cpp"), self.match("f")),
                                            (Path("b/10.cpp"), self.match("g"))])
        self.assertIn("30.cpp: 0x10 is defined by several files: 10.cpp, 10.cpp", out[0])
        self.assertIn("1 caller/target pairs", summary)

    def test_a_definition_other_files_cannot_use(self):
        target = (Path("10.cpp"), self.match("f", linkage=3))
        self.assertEqual(dds.symbol_problems([target]), ([], ""))
        out, _ = dds.symbol_problems([target, (Path("30.cpp"), self.match("c", (4, "f", 0x10)))])
        self.assertEqual(len(out), 1)
        self.assertIn("other files can't use", out[0])

    def test_nothing_recorded_is_not_a_pass(self):
        self.assertEqual(len(dds.symbol_problems([(Path("10.cpp"), dds.Result("MATCH"))])[0]), 1)
        self.assertEqual(len(dds.symbol_problems([(Path("10.cpp"), self.match("c", (4, "f", None)))])[0]), 1)
        self.assertEqual(dds.symbol_problems([(Path("10.cpp"), dds.Result("DIFFERENT"))]), ([], ""))

    def test_the_order_is_always_the_same(self):
        files = [(Path("10.cpp"), self.match("f")), (Path("20.cpp"), self.match("g")),
                 (Path("30.cpp"), self.match("c", (0x20, "G", 0x20), (9, "F", 0x10), (4, "F", 0x10), (1, "E", 0x10))),
                 (Path("100.cpp"), self.match("d", (4, "F", 0x10), (8, "g", 0x20), (12, "memcpy", 0x99)))]
        out, summary = dds.symbol_problems(files)
        self.assertEqual(out, ["30.cpp: 0x10 is f in 10.cpp\n  but E here, at +1",
                               "30.cpp: 0x10 is f in 10.cpp\n  but F here, at +4, +9",
                               "30.cpp: 0x20 is g in 20.cpp\n  but G here, at +20",
                               "100.cpp: 0x10 is f in 10.cpp\n  but F here, at +4"])
        self.assertTrue(summary.startswith("3 caller/target pairs at 5 places"))
        self.assertEqual(dds.symbol_problems(files[::-1]), (out, summary))


class Quality(unittest.TestCase):
    def found(self, **files):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "src"
            (src / "game").mkdir(parents=True)
            (src / "include" / "types").mkdir(parents=True)
            for name, text in files.items():
                path = src / ("include/types/A.h" if name == "header" else f"game/{name}.cpp")
                path.write_text(text, "utf-8")
            return [(f[0].rsplit("/", 1)[1], f[2], f[3]) for f in dds.quality_findings(src)]

    def test_tricks_are_reported(self):
        for code, kind in (("*(volatile int*)&a = 0;", "volatile"),
                           ("const float* __restrict p = d;", "alias hint"),
                           ("__declspec(noalias) void Grow(void* a);", "alias hint"),
                           ("[&]() { x = 1; }();", "wrapped to stop reordering"),
                           ("[&]\n    {\n        x = 1;\n    }();", "wrapped to stop reordering"),
                           ("struct EffectsWrap { ASubstances* ptr; };", "struct around one pointer"),
                           ("(void)index;", "does nothing"), ("x = x;", "does nothing"),
                           ("self->Num = self->Num;", "does nothing"), ("do { } while (0);", "does nothing")):
            self.assertIn(kind, [k for _, k, _ in self.found(a=code)], code)

    def test_ordinary_code_is_not_a_trick(self):
        code = ("// no volatile here, x = x; (void)x\n"
                "struct FSetElementId { int32 Index; };\n"
                "struct FPair { int* a; int* b; };\n"
                "a.x = x;\n"
                "this->Data = Data;\n"
                "x = x + 1;\n"
                "if (x == x) x = xs[0];\n"
                "std::x = x;\n"
                "Sort(list, [](int a, int b) { return a < b; });\n"
                "auto less = [&]() { return a < b; };\n"
                "int (*f)(void);\n"
                "void Run(void);\n"
                "do { ++i; } while (0 < i);\n"
                "Log(L\"volatile x = x;\");\n")
        kinds = {k for _, k, _ in self.found(a=code)}
        self.assertFalse(kinds & {name for name, _ in dds.TRICKS}, kinds)

    def test_placeholders_offsets_and_puns(self):
        code = ("void Unknown_1404665a0(void* obj) {\n"
                "    flag43c = loadFlag_0a8 + mark.unknown_18 + c->Field04;\n"
                "    a = *(int32*)((uint8*)obj + 0x5a4);\n"
                "    b = (T*)(obj->Class + 0x88);\n"
                "    c = *(uint64*)&name;\n"
                "}\n")
        self.assertEqual(sorted((kind, text) for _, kind, text in self.found(a=code)), [
            ("open name", "Field04"), ("open name", "Unknown_1404665a0"), ("open name", "flag43c"),
            ("open name", "loadFlag_0a8"), ("open name", "unknown_18"),
            ("raw offset", "(T*)(obj->Class + 0x88)"), ("raw offset", "(uint8*)obj + 0x5a4"),
            ("type pun", "*(uint64*)&name")])

    def test_honest_code_is_quiet(self):
        header = ("class A {\n    uint8 unknown_000[0x328];\n    int32 someInt;  // 0x328\n};\n"
                  'static_assert(offsetof(A, someInt) == 0x328, "layout");\n')
        code = ('// uses: Unknown_141178e40 = 0x141178e40\n/* flag43c\n*/\n'
                'const wchar_t* s = L"RenameMe";\n'
                "int32 value = someInt + 0x10 + (int32)hours + (uint64)num + 0x10;\n"
                "float x = *(float*)data + FMemory_Size;\n")
        self.assertEqual(self.found(header=header, a=code), [])

    def test_one_function_declared_two_ways(self):
        usual = "void Grow(TArray<float>* arr, int32 prevNum);\n"
        same = "void Grow(TArray<float>* list, int32 n);\n"
        odd = "void Grow(TArray<int32>* arr, int32 prevNum);\n"
        self.assertEqual(self.found(a=usual, b=same, c=odd), [("c.cpp", "declared two ways", "Grow")])
        self.assertEqual(len(self.found(a=usual, c=odd)), 2)  # nobody can say which one is right

    def test_the_command_never_fails(self):
        out = io.StringIO()
        with redirect_stdout(out), mock.patch.object(sys, "argv", ["dds.py", "quality"]), \
                mock.patch.object(sys.stdout, "reconfigure", create=True), \
                mock.patch.object(sys.stderr, "reconfigure", create=True):
            self.assertEqual(dds.main(), 0)
        self.assertIn("Advice only", out.getvalue())


class Equivalent(unittest.TestCase):
    """Equivalent records stay separate from matches and cannot be forged or left stale."""

    ADDR = 0x14046cfd0
    NAME = "AWorldTimeAndConditions::CalcInteraction"

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "repo"
        (self.root / "src" / "include").mkdir(parents=True)
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "attempts").mkdir()
        patch = mock.patch.object(dds, "SRC", self.root / "src")
        patch.start()
        self.addCleanup(patch.stop)
        self.funcs = dds.functions()

    def draft(self, extra=""):
        text = f'// address: 0x{self.ADDR:x}\n// name: {self.NAME}\n#include "core.h"\nvoid X() {{}}\n{extra}'
        (self.root / "attempts" / f"{self.ADDR:x}.cpp").write_text(text, "utf-8", newline="\n")
        return text

    def result(self, compiled=None, hint=True, status="DIFFERENT"):
        return mock.Mock(ok=False, status=status, hint=hint, hint_known=True, compiled_hash=compiled or "a" * 64,
                         unwind_problem=None, unwind_skipped=False)

    def record(self, draft, **over):
        fields = {
            "address": f"0x{self.ADDR:x}", "function": self.NAME, "state": "candidate",
            "draft": f"attempts/{self.ADDR:x}.cpp", "revision": "98750a3", "author": "first agent",
            "reviewer": "pending", "draft-sha256": dds.text_hash(draft),
            "inputs-sha256": dds.inputs_hash(draft), "result-sha256": "a" * 64,
        }
        fields.update(over)
        text = "".join(f"{k}: {v}\n" for k, v in fields.items())
        text += "differences:\n- +14b: register order in one byte compare\n"
        (self.root / "attempts" / f"{self.ADDR:x}.equiv").write_text(text, "utf-8", newline="\n")
        return fields

    def info(self, hint=True, **kw):
        return dds.equiv_info(self.ADDR, self.funcs, self.result(hint=hint, **kw), checked=True)

    @staticmethod
    def block(game, yours):
        return (["GAME  " + "  +000  " + x for x in game]
                + ["YOURS " + "  +000  " + x for x in yours])

    def test_only_place_differences_are_hinted(self):
        for g, y in (("cmp byte ptr [rsi + rcx], 1", "cmp byte ptr [rcx + rsi], 1"),
                     ("mov rbx, qword ptr [rcx + 0x470]", "mov rdi, qword ptr [rcx + 0x470]"),
                     ("mov qword ptr [rsp + 0x40], rsi", "mov qword ptr [rsp + 0x50], rsi")):
            self.assertTrue(dds.only_place_lines(self.block([g], [y])), (g, y))
        self.assertFalse(dds.only_place_lines(self.block(["mov eax, 1"], ["mov eax, 2"])))
        self.assertFalse(dds.only_place_lines(self.block(["call 0x140477b60"], ["call 0x140477b60", "rol rax, 1"])))
        self.assertFalse(dds.only_place_lines(self.block(["je +020"], ["jne +020"])))
        for g, y in (("sub rax, rbx", "sub rbx, rax"),
                     ("movss xmm0, xmm1", "movss xmm1, xmm0")):
            self.assertFalse(dds.only_place_lines(self.block([g], [y])), (g, y))
        self.assertFalse(dds.only_place_lines(self.block(
            ["mov qword ptr [rsp + 8], rax", "mov rbx, qword ptr [rsp + 8]"],
            ["mov qword ptr [rsp + 8], rax", "mov rbx, qword ptr [rsp + 0x10]"])))

    def test_candidate_and_confirmed_rules(self):
        draft = self.draft()
        self.record(draft)
        self.assertTrue(self.info()["valid"])
        self.record(draft, state="confirmed", reviewer="second agent")
        self.assertTrue(self.info()["valid"])
        self.record(draft, state="confirmed", reviewer="first agent")
        self.assertIn("reviewer must be a different agent from the author", "; ".join(self.info()["problems"]))
        for reviewer in ("", "pending", "none"):
            self.record(draft, state="confirmed", reviewer=reviewer)
            self.assertFalse(self.info()["valid"], reviewer)
        self.record(draft, state="proven")
        self.assertIn("state must be candidate or confirmed", "; ".join(self.info()["problems"]))

    def test_stale_record_invalidates_on_draft_header_or_result_change(self):
        draft = self.draft()
        self.record(draft)
        self.assertTrue(self.info()["valid"])
        (self.root / "attempts" / f"{self.ADDR:x}.cpp").write_text(draft + "// changed\n", "utf-8")
        self.assertIn("stale", "; ".join(self.info()["problems"]))
        draft = self.draft()
        self.record(draft)
        (self.root / "src" / "include" / "core.h").write_text("// new header\n", "utf-8")
        self.assertIn("stale", "; ".join(self.info()["problems"]))
        draft = self.draft()
        self.record(draft)
        info = dds.equiv_info(self.ADDR, self.funcs, self.result(compiled="b" * 64), checked=True)
        self.assertIn("compiled result changed", "; ".join(info["problems"]))

    def test_wrong_difference_or_tricks_do_not_count(self):
        draft = self.draft()
        self.record(draft)
        info = self.info(hint=False)
        self.assertIn("not only register/slot/address differences", "; ".join(info["problems"]))
        bad = self.draft("volatile int x;\n")
        self.record(bad)
        self.assertIn("trick", "; ".join(self.info()["problems"]))
        bad = self.draft("__asm { ret }\n")
        self.record(bad)
        self.assertIn("assembly", "; ".join(self.info()["problems"]))

    def test_wrong_target_is_not_an_equivalent_draft(self):
        draft = self.draft()
        self.record(draft)
        self.assertIn("not an equivalent draft", "; ".join(self.info(status="WRONG TARGET")["problems"]))
        self.assertIn("not an equivalent draft", "; ".join(self.info(status="NOT SUPPORTED")["problems"]))

    def test_solved_function_cannot_keep_an_equivalent_record(self):
        draft = self.draft()
        self.record(draft, state="confirmed", reviewer="second agent")
        (self.root / "src" / "game" / f"{self.ADDR:x}.cpp").write_text(draft, "utf-8")
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "10", "name": self.NAME, "kind": "game"}}
        match = mock.Mock(ok=True, status="MATCH", uses={}, symbol=(self.NAME, 2), refs=[],
                          detail="", summary="", hint="", hint_known=True, compiled_hash="a" * 64)
        out = io.StringIO()
        with mock.patch.object(dds, "check_types", return_value=None), \
                mock.patch.object(dds, "check_file", return_value=match), \
                mock.patch.object(dds, "functions", return_value=funcs), \
                redirect_stdout(out):
            code = dds.cmd_verify(mock.Mock(ci=True))
        self.assertEqual(code, 1, out.getvalue())
        self.assertIn("delete the equivalent record", out.getvalue())
        self.assertIn("1 problems", out.getvalue())

    def test_review_allows_deleting_a_record_for_a_solved_function(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import review_pr
        def git(*args):
            subprocess.run(["git", "-C", str(self.root), "-c", "user.name=t", "-c", "user.email=t@localhost", *args],
                           check=True, capture_output=True)
        solved = self.root / "src" / "game" / f"{self.ADDR:x}.cpp"
        record = self.root / "attempts" / f"{self.ADDR:x}.equiv"
        solved.write_text("int a;\n", "utf-8")
        record.write_text("x\n", "utf-8")
        git("init", "-q", "-b", "main")
        git("add", "-A")
        git("commit", "-qm", "base")
        git("switch", "-qc", "pr")
        record.unlink()
        git("commit", "-qam", "delete record")
        git("switch", "-q", "main")
        out = io.StringIO()
        with mock.patch.object(review_pr, "ROOT", self.root), \
                mock.patch.object(review_pr, "REPO", str(self.root)), \
                mock.patch.dict(review_pr.git.__kwdefaults__, cwd=self.root), \
                mock.patch.object(dds, "load_game", return_value=None), \
                mock.patch.object(dds, "cmd_verify", return_value=0), redirect_stdout(out):
            self.assertEqual(review_pr.main("pr"), 0, out.getvalue())
        self.assertNotIn("deletes the attempt", out.getvalue())

    def test_record_never_changes_matched_number(self):
        draft = self.draft()
        self.record(draft, state="confirmed", reviewer="second agent")
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "10", "name": self.NAME, "kind": "game"}}
        out = io.StringIO()
        with mock.patch.object(dds, "check_types", return_value=None), \
                mock.patch.object(dds, "check_file", return_value=self.result()), \
                mock.patch.object(dds, "functions", return_value=funcs), \
                redirect_stdout(out):
            code = dds.cmd_verify(mock.Mock(ci=True))
        self.assertEqual(code, 0, out.getvalue())
        last = out.getvalue().splitlines()
        self.assertIn("0 of 1 game functions match", last[-2])
        self.assertTrue(last[-1].startswith("equivalent (not counted as matches): 1 confirmed, 0 candidate"))
        self.assertTrue(any("equivalent confirmed (not counted as match)" in x for x in last))

    def test_unwind_problem_passes_refuses_and_missing(self):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "x.cpp"
            src.write_text("// address: 0x1000\n", "utf-8")
            same = [(0, 2, (b"", None, None))]
            with mock.patch.object(dds, "compile_file", return_value=(True, "")), \
                    mock.patch.object(dds, "Obj", return_value=object()), \
                    mock.patch.object(dds, "header", return_value=(0x1000, "F", {})), \
                    mock.patch.object(dds, "object_unwind", return_value=same):
                with mock.patch.object(dds, "game_unwind", return_value=same):
                    self.assertIsNone(dds.unwind_problem(src, 0x1000, object(), 2))
                with mock.patch.object(dds, "game_unwind", return_value=[]):
                    self.assertIn("exception table", dds.unwind_problem(src, 0x1000, object(), 2))
                with mock.patch.object(dds, "game_unwind", side_effect=TypeError("missing")):
                    self.assertIn("unwind data", dds.unwind_problem(src, 0x1000, object(), 2))
                with mock.patch.object(dds, "object_unwind", return_value=[]), \
                        mock.patch.object(dds, "game_unwind", return_value=[]):
                    self.assertIsNone(dds.unwind_problem(src, 0x1000, object(), 2))
            with mock.patch.object(dds, "compile_file", return_value=(False, "error")):
                self.assertIn("did not compile", dds.unwind_problem(src, 0x1000, object(), 2))

    def test_place_hint_passes_compiled_object_to_unwind_check(self):
        src = Path("attempts/x.cpp")
        obj = object()
        with mock.patch.object(dds, "unwind_problem", return_value=None) as check:
            dds.place_hint(dds.Result("DIFFERENT"), src, 0x1000, object(), 10, obj, "Fn")
        check.assert_called_once()
        self.assertEqual(check.call_args[0][4:], (obj, "Fn"))

    def test_place_hint_says_when_unwind_differs_or_cannot_be_compared(self):
        src = Path("attempts/x.cpp")
        with mock.patch.object(dds, "unwind_problem", return_value=None):
            r = dds.Result("DIFFERENT")
            dds.place_hint(r, src, 0x1000, object(), 10)
        self.assertIn("unwind data match", r.hint)
        self.assertIsNone(r.unwind_problem)
        for why in ("its exception table (prologue, pieces or handler) differs from the game's",
                    "its unwind data is missing or cannot be compared"):
            with mock.patch.object(dds, "unwind_problem", return_value=why):
                r = dds.Result("DIFFERENT")
                dds.place_hint(r, src, 0x1000, object(), 10)
            self.assertEqual(r.unwind_problem, why)
            self.assertIn("not equivalent", r.hint)
            self.assertIn(why, r.hint)
            self.assertNotIn("only register/slot/address differences", r.hint)

    def test_unwind_difference_or_missing_data_refuses_equivalent_record(self):
        draft = self.draft()
        self.record(draft)
        self.assertTrue(self.info()["valid"])
        for why in ("its exception table (prologue, pieces or handler) differs from the game's",
                    "its unwind data is missing or cannot be compared"):
            res = self.result(hint=f"not equivalent: unwind data check failed: {why}")
            res.unwind_problem = why
            info = dds.equiv_info(self.ADDR, self.funcs, res, checked=True)
            self.assertFalse(info["valid"])
            self.assertIn("unwind data differs or cannot be compared", "; ".join(info["problems"]))
            out = io.StringIO()
            with mock.patch.object(dds, "load_game", return_value=mock.Mock()), \
                    mock.patch.object(dds, "check_file", return_value=res), redirect_stdout(out):
                self.assertEqual(dds.cmd_equiv(mock.Mock(addr=self.ADDR)), 1)
            self.assertIn("unwind data differs or cannot be compared", out.getvalue())

    def test_no_game_skips_unwind_check_openly(self):
        draft = self.draft()
        self.record(draft)
        res = mock.Mock(ok=False, status="DIFFERENT", hint="", hint_known=False, compiled_hash="a" * 64,
                        summary="12 bytes, the game has 14", detail="", unwind_problem=None, unwind_skipped=True)
        out = io.StringIO()
        with mock.patch.object(dds, "load_game", side_effect=SystemExit("game not set up")), \
                mock.patch.object(dds, "check_file", return_value=res), redirect_stdout(out):
            self.assertEqual(dds.cmd_equiv(mock.Mock(addr=self.ADDR)), 0)
        self.assertIn("unwind data not checked: no game was used", out.getvalue())
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "10", "name": self.NAME, "kind": "game"}}
        out = io.StringIO()
        with mock.patch.object(dds, "check_types", return_value=None), \
                mock.patch.object(dds, "check_file", return_value=res), \
                mock.patch.object(dds, "functions", return_value=funcs), redirect_stdout(out):
            self.assertEqual(dds.cmd_verify(mock.Mock(ci=True)), 0)
        self.assertIn("unwind data not checked: no game was used", out.getvalue())

    def test_next_hides_confirmed_unless_asked(self):
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "10", "name": self.NAME, "kind": "game"}}
        draft = self.draft()
        self.record(draft, state="confirmed", reviewer="second agent")
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                mock.patch.object(dds, "open_pr_addresses", return_value=(set(), None)):
            out = io.StringIO()
            with redirect_stdout(out):
                dds.cmd_next(mock.Mock(min=0, max=100, count=8, closest=False))
            self.assertNotIn(f"0x{self.ADDR:x} ", out.getvalue())
            out = io.StringIO()
            with redirect_stdout(out):
                dds.cmd_next(mock.Mock(min=0, max=100, count=8, closest=False, include_equivalent=True))
            self.assertIn(f"0x{self.ADDR:x} ", out.getvalue())
            self.assertIn("equivalent confirmed", out.getvalue())


class Notes(unittest.TestCase):
    ADDR = 0x140489f40

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "repo"
        (self.root / "src" / "include").mkdir(parents=True)
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "attempts").mkdir()
        patch = mock.patch.object(dds, "SRC", self.root / "src")
        patch.start()
        self.addCleanup(patch.stop)
        self.note = self.root / "attempts" / f"{self.ADDR:x}.md"

    def put_note(self, text):
        self.note.write_text(text, "utf-8", newline="\n")

    def good_note(self):
        return (f"# 0x{self.ADDR:x} SubstanceFloatMapRemove\n- revision: 98750a3\n"
                "- best clean score: 74 of 107 instructions, 40 of 349 bytes right; function size 349 bytes\n"
                "- function: removes one substance key from a float map and returns 1 when found, 0 otherwise.\n"
                "- certain: the lookup loop and the removal call.\n- guessed: the local map layout.\n"
                "- differences: DIFFERENT: 40 of 349 bytes right, 74 of 107 instructions match\n"
                "- real cause: a return value kept across a call.\n- calls that differ: none found\n"
                "- declaration conflicts: none found\n"
                "- tried: edit the first jump -> 40/349 -> 40/349, no change\n"
                "- next: move the return value load across the call\n- related: none known\n")

    def test_notes_are_linted_for_format_and_private_text(self):
        self.put_note(self.good_note())
        self.assertEqual(dds.lint_attempts(), [])
        self.assertEqual(dds.find_note(self.ADDR), self.note)
        self.put_note(self.good_note().replace("98750a3", "C:\\x"))
        self.assertTrue(any("REFUSED" in x for x in dds.lint_attempts()))
        self.put_note(self.good_note().replace("- next: move the return value load across the call\n", ""))
        self.assertTrue(any("'next:'" in x for x in dds.lint_attempts()))
        self.put_note(self.good_note().replace("- guessed: the local map layout.", "- guessed: TODO"))
        self.assertTrue(any("TODO" in x for x in dds.lint_attempts()))
        self.put_note(self.good_note().replace("- next: move the return value load across the call", "- next: "))
        self.assertTrue(any("empty" in x for x in dds.lint_attempts()))
        self.put_note(self.good_note().replace("edit the first jump -> 40/349 -> 40/349, no change", "edit the first jump, no change"))
        self.assertTrue(any("->" in x for x in dds.lint_attempts()))
        self.put_note(self.good_note() + "".join(f"- tried: extra {i} -> 1 -> 2\n" for i in range(40)))
        self.assertTrue(any("40 lines" in x for x in dds.lint_attempts()))

    def test_note_template_fills_what_the_tool_knows(self):
        r = dds.Result("DIFFERENT", "12 bytes, the game has 14\n  0x1: wrong thing")
        r.summary = "10 of 12 bytes right, 3 of 4 instructions match"
        r.hints = ["Hints only: estimates", "  1 shifted calls: Foo: GAME +0, YOURS +4 (~line 7)",
                   "  Registers YOURS->GAME: rdi->rbx (1)"]
        r.warnings = ["WARNING: declaration conflicts with solved code (warning only; status and score unchanged):",
                      "  x.cpp: 0x10 is A but B here, at +4"]
        r.lines = ["GAME   +0 call 0x10", "YOURS +4 call 0x10"]
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "12", "name": "SubstanceFloatMapRemove"}}
        text = dds.note_template(self.ADDR, funcs, r)
        for label in dds.NOTE_LABELS:
            self.assertIn(f"- {label}:", text)
        self.assertIn("10 of 12 bytes right, 3 of 4 instructions match; function size 12 bytes", text)
        self.assertIn("1 shifted calls", text)
        self.assertIn("declaration conflicts with solved code", text)
        self.assertIn("TODO", text)
        self.assertEqual(dds.note_problems(text, self.ADDR), ["fill in or remove every TODO template placeholder"])

    def test_show_and_next_point_to_note(self):
        self.put_note(self.good_note())
        funcs = {self.ADDR: {"address": f"0x{self.ADDR:x}", "size": "10", "sha256": "x",
                             "name": "SubstanceFloatMapRemove", "kind": "game"}}
        game = mock.Mock()
        game.read.return_value = b"\xc3"
        out = io.StringIO()
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "load_game", return_value=game), \
                mock.patch.object(dds, "show_lines", return_value=["  +000  ret"]), \
                mock.patch.object(dds, "solved_files", return_value=[]), redirect_stdout(out):
            dds.cmd_show(mock.Mock(addr=[self.ADDR], callers=False))
        self.assertIn(f"handover note: attempts/{self.ADDR:x}.md", out.getvalue())
        self.assertIn("removes one substance key", out.getvalue())
        out = io.StringIO()
        with mock.patch.object(dds, "functions", return_value=funcs), \
                mock.patch.object(dds, "solved_files", return_value=[]), \
                mock.patch.object(dds, "open_pr_addresses", return_value=(set(), None)), redirect_stdout(out):
            dds.cmd_next(mock.Mock(min=0, max=100, count=8, closest=False))
        self.assertIn(f"note: attempts/{self.ADDR:x}.md", out.getvalue())



class NoteReview(unittest.TestCase):
    ADDR = 0x140000010

    def setUp(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import review_pr
        self.review_pr = review_pr

    def note(self, addr, **over):
        text = (f"# 0x{addr:x} Fn\n- revision: abc\n- best clean score: 1 of 2 bytes right, 1 of 1 instructions match;"
                " function size 2 bytes\n- function: does a thing.\n- certain: the call.\n- guessed: none\n"
                "- differences: DIFFERENT: 1 of 2 bytes right\n- real cause: wrong width\n"
                "- calls that differ: none found\n- declaration conflicts: none found\n"
                "- tried: change width -> 1/1 -> 1/1\n- next: try the other width\n- related: none known\n")
        for k, v in over.items():
            text = text.replace(f"- {k}: {v[0]}", f"- {k}: {v[1]}")
        return text

    def test_changed_attempt_needs_an_updated_complete_note(self):
        with tempfile.TemporaryDirectory() as tmp:
            tree = Path(tmp)
            (tree / "attempts").mkdir()
            cpp = f"attempts/{self.ADDR:x}.cpp"
            md = f"attempts/{self.ADDR:x}.md"
            # Old untouched attempts and solved files are not checked here.
            self.assertEqual(self.review_pr.note_requirement_problems(Path(tmp), [("M", "src/game/1.cpp")]), [])
            # A new or improved attempt without a note fails.
            self.assertTrue(any("missing required handover note" in x for x in
                                self.review_pr.note_requirement_problems(tree, [("A", cpp)])))
            (tree / md).write_text(self.note(self.ADDR), "utf-8")
            # The note must be updated in the same pull request.
            self.assertTrue(any("not updated" in x for x in
                                self.review_pr.note_requirement_problems(tree, [("M", cpp)])))
            self.assertEqual(self.review_pr.note_requirement_problems(tree, [("M", cpp), ("M", md)]), [])
            # Template placeholders or missing fields in a changed note fail.
            (tree / md).write_text(self.note(self.ADDR).replace("- guessed: none", "- guessed: TODO"), "utf-8")
            problems = self.review_pr.note_requirement_problems(tree, [("M", cpp), ("M", md)])
            self.assertTrue(any("TODO" in x for x in problems))
            self.assertTrue(all("fill in" in x or "TODO" in x for x in problems))
            (tree / md).write_text(self.note(self.ADDR).replace("- next: try the other width\n", ""), "utf-8")
            self.assertTrue(any("'next:'" in x for x in
                                self.review_pr.note_requirement_problems(tree, [("M", cpp), ("M", md)])))
            # Deleting a note when the function is solved is allowed (solved-file deletion is checked in main).
            (tree / md).write_text(self.note(self.ADDR), "utf-8")
            self.assertEqual(self.review_pr.note_requirement_problems(tree, [("D", md)]), [])

    def test_notes_only_compares_base_and_head(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)

            def git(*args):
                subprocess.run(["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@localhost", *args],
                               check=True, capture_output=True)

            git("init", "-q", "-b", "main")
            (root / "x.txt").write_text("base\n", "utf-8")
            git("add", ".")
            git("commit", "-qm", "base")
            git("switch", "-qc", "pr")
            (root / "attempts").mkdir()
            cpp = f"attempts/{self.ADDR:x}.cpp"
            md = f"attempts/{self.ADDR:x}.md"
            (root / cpp).write_text("// attempt\n", "utf-8")
            git("add", ".")
            git("commit", "-qm", "attempt without note")
            out = io.StringIO()
            with redirect_stdout(out):
                self.assertEqual(self.review_pr.notes_only("main", "HEAD", root=root), 1)
            self.assertIn("missing required handover note", out.getvalue())
            (root / md).write_text(self.note(self.ADDR), "utf-8")
            git("add", ".")
            git("commit", "-qm", "add note")
            out = io.StringIO()
            with redirect_stdout(out):
                self.assertEqual(self.review_pr.notes_only("main", "HEAD", root=root), 0)
            self.assertIn("OK, notes complete", out.getvalue())

class Warnings(unittest.TestCase):
    """Declaration warnings separate solved conflicts from draft conflicts and never alter results."""

    DRAFT, PROVIDER, EXTERNAL, SHARED, OTHER = 0x140000010, 0x140000001, 0x140000003, 0x140000005, 0x140000020

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "repo"
        (self.root / "src" / "include").mkdir(parents=True)
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "attempts").mkdir()
        patch = mock.patch.object(dds, "SRC", self.root / "src")
        patch.start()
        self.addCleanup(patch.stop)
        self.put(self.root / "attempts" / f"{self.DRAFT:x}.cpp", self.DRAFT, "DraftFn",
                 ["Helper = 0x140000001", "External = 0x140000003", "Shared = 0x140000005"])
        self.put(self.root / "src" / "game" / f"{self.PROVIDER:x}.cpp", self.PROVIDER, "Helper")
        self.put(self.root / "src" / "game" / "140000004.cpp", 0x140000004, "SolvedCaller",
                 ["External = 0x140000003"])
        self.put(self.root / "attempts" / f"{self.OTHER:x}.cpp", self.OTHER, "OtherDraft",
                 ["External = 0x140000003", "Shared = 0x140000005"])
        self.put(self.root / "attempts" / "140000030.cpp", 0x140000030, "OtherCaller",
                 ["DraftFn = 0x140000010"])
        self.records = {
            self.DRAFT: ("?DraftFn@@YAXXZ", 2, [(0, "?WrongHelper@@YAXXZ", self.PROVIDER),
                                               (4, "?WrongExternal@@YAXXZ", self.EXTERNAL),
                                               (8, "?MineShared@@YAXXZ", self.SHARED)]),
            self.PROVIDER: ("?Helper@@YAXXZ", 2, []),
            0x140000004: ("?SolvedCaller@@YAXXZ", 2, [(0, "?External@@YAXXZ", self.EXTERNAL)]),
            self.OTHER: ("?OtherDraft@@YAXXZ", 2, [(0, "?OtherExternal@@YAXXZ", self.EXTERNAL),
                                                  (4, "?OtherShared@@YAXXZ", self.SHARED)]),
            0x140000030: ("?OtherCaller@@YAXXZ", 2, [(0, "?WrongCaller@@YAXXZ", self.DRAFT)]),
        }
        def fake(path, text, header_digest):
            ent = self.records.get(int(path.stem, 16))
            if not ent:
                return None
            sym, storage, refs = ent
            return {"hash": dds._symbol_text_hash(text, header_digest), "va": int(path.stem, 16),
                    "symbol": sym, "storage": storage, "refs": [list(x) for x in refs]}
        self.patches = [mock.patch.object(dds, "_compile_symbol_record", side_effect=fake),
                        mock.patch.object(dds, "_load_symbol_cache", return_value={}),
                        mock.patch.object(dds, "_save_symbol_cache")]
        for p in self.patches:
            p.start()
            self.addCleanup(p.stop)
        self.draft = self.root / "attempts" / f"{self.DRAFT:x}.cpp"

    def put(self, path, addr, name, uses=()):
        text = f"// address: 0x{addr:x}\n// name: {name}\n" + "".join(f"// uses: {u}\n" for u in uses)
        text += '#include "core.h"\nvoid F() {}\n'
        path.write_text(text, "utf-8", newline="\n")

    def test_warnings_separate_solved_and_other_drafts(self):
        r = dds.Result("DIFFERENT", symbol=("?DraftFn@@YAXXZ", 2),
                       refs=[(0, "?WrongHelper@@YAXXZ", self.PROVIDER),
                             (4, "?WrongExternal@@YAXXZ", self.EXTERNAL),
                             (8, "?MineShared@@YAXXZ", self.SHARED)])
        r.score, r.summary = (1, 1, 0, 0), "test"
        warnings = dds.draft_symbol_warnings(self.draft, r, dds.functions())
        text = "\n".join(warnings)
        self.assertIn("conflicts with solved code", text)
        self.assertIn("conflicts with other drafts", text)
        solved_part, draft_part = text.split("conflicts with other drafts", 1)
        self.assertIn("Helper", solved_part)
        self.assertIn("solved code uses ?External@@YAXXZ", solved_part)
        self.assertNotIn("OtherShared", solved_part)
        self.assertIn("OtherShared", draft_part)
        self.assertIn("WrongCaller", draft_part)
        self.assertNotIn("solved code", draft_part)
        self.assertEqual((r.status, r.score), ("DIFFERENT", (1, 1, 0, 0)))

    def test_warning_does_not_change_status_or_score(self):
        def fake_compare(*a, **k):
            r = dds.Result("DIFFERENT", symbol=("?DraftFn@@YAXXZ", 2),
                           refs=[(0, "?WrongHelper@@YAXXZ", self.PROVIDER)])
            r.score, r.summary = (1, 2, -3, -4), "unchanged"
            return r
        with mock.patch.object(dds, "compare", side_effect=fake_compare):
            out = dds.check_file(self.draft, dds.functions())
        self.assertEqual((out.status, out.score, out.summary), ("DIFFERENT", (1, 2, -3, -4), "unchanged"))
        self.assertTrue(out.warnings)



class WarningCache(unittest.TestCase):
    DRAFT, PROVIDER = 0x140000010, 0x140000001

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name) / "repo"
        (self.root / "src" / "include" / "types").mkdir(parents=True)
        (self.root / "src" / "game").mkdir()
        (self.root / "attempts").mkdir()
        self.header = self.root / "src" / "include" / "types" / "A.h"
        self.header.write_text("struct A { int x; };\n", "utf-8")
        self.provider = self.root / "src" / "game" / f"{self.PROVIDER:x}.cpp"
        self.put(self.provider, self.PROVIDER, "Helper")
        self.draft = self.root / "attempts" / f"{self.DRAFT:x}.cpp"
        self.put(self.draft, self.DRAFT, "DraftFn", ["Helper = 0x140000001"])
        for patch in (mock.patch.object(dds, "SRC", self.root / "src"),
                      mock.patch.object(dds, "LOCAL", self.root / ".local")):
            patch.start()
            self.addCleanup(patch.stop)
        self.calls = []
        self.real_compile_record = dds._compile_symbol_record

        def fake(path, text, header_digest):
            self.calls.append(path.name)
            return {"hash": dds._symbol_text_hash(text, header_digest), "va": int(path.stem, 16),
                    "symbol": "?WrongHelper@@YAXXZ" if path == self.provider else "?DraftFn@@YAXXZ",
                    "storage": 2, "refs": []}

        patch = mock.patch.object(dds, "_compile_symbol_record", side_effect=fake)
        patch.start()
        self.addCleanup(patch.stop)
        self.result = dds.Result("DIFFERENT", symbol=("?DraftFn@@YAXXZ", 2),
                                 refs=[(0, "?WrongHelper@@YAXXZ", self.PROVIDER)])

    def put(self, path, addr, name, uses=()):
        text = f"// address: 0x{addr:x}\n// name: {name}\n" + "".join(f"// uses: {u}\n" for u in uses)
        text += '#include "core.h"\nvoid F() {}\n'
        path.write_text(text, "utf-8", newline="\n")

    def test_cache_reuses_and_invalidates_on_header_or_provider_change(self):
        first = dds.draft_symbol_warnings(self.draft, self.result, {})
        self.assertEqual(len(self.calls), 1)
        self.assertEqual(dds.draft_symbol_warnings(self.draft, self.result, {}), first)
        self.assertEqual(len(self.calls), 1)
        self.header.write_text("struct A { int y; };\n", "utf-8")
        dds.draft_symbol_warnings(self.draft, self.result, {})
        self.assertEqual(len(self.calls), 2)
        self.provider.write_text(self.provider.read_text("utf-8") + "// changed\n", "utf-8")
        dds.draft_symbol_warnings(self.draft, self.result, {})
        self.assertEqual(len(self.calls), 3)

    def test_warnings_do_not_depend_on_a_warm_cache(self):
        dds.draft_symbol_warnings(self.draft, self.result, {})
        warm = dds.draft_symbol_warnings(self.draft, self.result, {})
        (self.root / ".local" / "symbol-cache.json").unlink()
        self.assertEqual(dds.draft_symbol_warnings(self.draft, self.result, {}), warm)

    def test_missing_compiler_and_missing_local_are_harmless(self):
        local = self.root / "no-local-yet"
        with mock.patch.object(dds, "LOCAL", local), \
                mock.patch.object(dds, "_compile_symbol_record", side_effect=self.real_compile_record), \
                mock.patch.object(dds, "compile_file", side_effect=SystemExit("compiler not installed")):
            self.assertEqual(dds.draft_symbol_warnings(self.draft, self.result, {}), [])
        self.assertFalse(local.exists())

class UnwindTable(unittest.TestCase):
    """Unwind chains and relocations in object files normalise to the game's offsets."""

    def test_chained_unwind_returns_its_target(self):
        data = bytes([0x21, 0, 0, 0]) + b"0123456789ab"
        seen = []

        def chain(pos):
            seen.append(pos)
            return ("target", pos)

        info = dds.unwind_info(lambda at, n: data[at:at + n], lambda at: 0, 0, chain)
        self.assertEqual(info, (data[:4], "chained", ("target", 4)))
        self.assertEqual(seen, [4])

    def test_game_unwind_normalises_a_chain_target_address(self):
        mem = bytearray(0x3000)
        mem[0x2000:0x2004] = b"\x01\x00\x00\x00"
        mem[0x2010:0x2014] = b"\x21\x00\x00\x00"
        struct.pack_into("<III", mem, 0x2014, 0x100, 0x120, 0x2000)
        struct.pack_into("<III", mem, 0x2f00, 0x100, 0x120, 0x2000)
        struct.pack_into("<III", mem, 0x2f0c, 0x120, 0x140, 0x2010)

        class Game:
            pdata = (0x2f00, 24)

            def read(self, va, size):
                rva = va - dds.BASE
                return bytes(mem[rva:rva + size]) if 0 <= rva and rva + size <= len(mem) else None

        game = Game()
        root = (b"\x01\x00\x00\x00", None, None)
        expected = [(0, 0x20, root),
                    (0x20, 0x40, (b"\x21\x00\x00\x00", "chained", (0, 0x20, root)))]
        self.assertEqual(dds.game_unwind(game, dds.BASE + 0x100, 0x40), expected)
        # A moved target record with the same contents is the same unwind data.
        mem[0x2100:0x2104] = b"\x01\x00\x00\x00"
        struct.pack_into("<III", mem, 0x2014, 0x100, 0x120, 0x2100)
        self.assertEqual(dds.game_unwind(game, dds.BASE + 0x100, 0x40), expected)
        # A different target range or target prologue is a real difference.
        mem[0x2100:0x2104] = b"\x09\x00\x00\x00"
        self.assertNotEqual(dds.game_unwind(game, dds.BASE + 0x100, 0x40), expected)
        mem[0x2100:0x2104] = b"\x01\x00\x00\x00"
        struct.pack_into("<III", mem, 0x2014, 0x110, 0x120, 0x2100)
        self.assertNotEqual(dds.game_unwind(game, dds.BASE + 0x100, 0x40), expected)

    def test_object_unwind_resolves_chain_relocations_like_the_game(self):
        names = [".text", ".pdata", ".xdata", ".xdata"]
        pdata = bytes(24)
        root = bytes([1, 0, 0, 0])
        chain = bytes([0x21, 0, 0, 0]) + bytes(12)
        blob = bytearray(20 + 40 * len(names))
        offsets = []
        for name, data in zip(names, [b"", pdata, root, chain]):
            raw = len(blob) if data else 0
            offsets.append((raw, len(data)))
            blob += data
        for i, name in enumerate(names):
            blob[20 + 40 * i:20 + 40 * i + len(name)] = name.encode()
        # .pdata: two entries; entry 1 chains to entry 0's text range and .xdata record.
        blob[offsets[1][0] + 0x04:offsets[1][0] + 0x08] = struct.pack("<I", 0x20)
        blob[offsets[1][0] + 0x0c:offsets[1][0] + 0x10] = struct.pack("<I", 0x20)
        blob[offsets[1][0] + 0x10:offsets[1][0] + 0x14] = struct.pack("<I", 0x40)
        blob[offsets[3][0] + 8:offsets[3][0] + 12] = struct.pack("<I", 0x20)
        syms = {
            1: ("Fn", 0, 1, 0x20, 2),
            2: ("$LN", 0, 1, 0, 0),
            3: ("u0", 0, 3, 0, 0),
            4: ("u1", 0, 4, 0, 0),
        }
        secs = [
            (0, 0, 0, []),
            (0, len(pdata), offsets[1][0],
             [(0, 2, 4), (4, 2, 4), (8, 3, 4), (12, 2, 4), (16, 2, 4), (20, 4, 4)]),
            (0, len(root), offsets[2][0], []),
            (0, len(chain), offsets[3][0], [(4, 2, 4), (8, 2, 4), (12, 3, 4)]),
        ]

        class Obj:
            d = bytes(blob)

            def __init__(self):
                self.secs = secs
                self.syms = syms

            def data(self, sec):
                _, size, raw, _ = self.secs[sec - 1]
                return self.d[raw:raw + size] if raw else bytes(size)

        ours = dds.object_unwind(Obj(), "Fn")
        root_info = (root, None, None)
        self.assertEqual(ours, [
            (0, 0x20, root_info),
            (0x20, 0x40, (chain[:4], "chained", (0, 0x20, root_info))),
        ])


class JumpText(unittest.TestCase):
    def test_a_jump_inside_the_function_shows_the_line_it_goes_to(self):
        code = bytes.fromhex("01c0" "78fc" "7510" "c3")  # add; js to the add; jne out of the function; ret
        lines = dds.show_lines(None, {}, code, 0x1000, fields={})
        self.assertEqual(lines[1].split(), ["+002", "js", "+000"])
        self.assertEqual(lines[2].split(), ["+004", "jne", "0x1016"])


if __name__ == "__main__":
    unittest.main()
