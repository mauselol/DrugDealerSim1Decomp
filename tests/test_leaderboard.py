"""The leaderboard must credit the right people and publish nothing private.

Uses small repositories of its own, so it does not depend on what is solved here.
"""
import base64
import hashlib
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import make_leaderboard as board  # noqa: E402

ALICE = ("Alice A", "1+Alice@users.noreply.github.com")
BOB = ("Bob B", "bob@users.noreply.github.com")
MAINTAINER = ("Maintainer", "2+boss@users.noreply.github.com")


class Repo:
    def __init__(self, path, sizes):
        self.path = Path(path)
        self.path.mkdir()
        self.git("init", "-q")
        self.git("symbolic-ref", "HEAD", "refs/heads/main")
        rows = "".join(f"0x{a},{size},x,{name},game\n" for a, (size, name) in sizes.items())
        self.write("functions.csv", "address,size,sha256,name,kind\n" + rows + "0xfff,7,x,,glue\n")
        self.commit(MAINTAINER, "start")

    def git(self, *args, who=MAINTAINER):
        env = {**os.environ, "GIT_CONFIG_GLOBAL": os.devnull, "GIT_CONFIG_NOSYSTEM": "1",
               "GIT_AUTHOR_NAME": who[0], "GIT_AUTHOR_EMAIL": who[1],
               "GIT_COMMITTER_NAME": who[0], "GIT_COMMITTER_EMAIL": who[1]}
        subprocess.run(["git", "-C", str(self.path), *args], check=True, capture_output=True, env=env)

    def write(self, name, text):
        f = self.path / name
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_text(text, "utf-8")

    def commit(self, who, message="change"):
        self.git("add", "-A")
        self.git("commit", "-q", "-m", message, who=who)

    def solve(self, addr, who, text=None):
        self.write(f"src/game/{addr}.cpp", text or f"// {addr}\n")
        self.commit(who)

    def merge(self, branch):
        self.git("merge", "-q", "--no-ff", "-m", "merge", branch)

    def credits(self):
        return {f["address"]: f["who"][1] for f in board.solved(self.path)[0]}


class Leaderboard(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.tmp = Path(tmp.name)
        self.repo = Repo(self.tmp / "repo", {a: (size, "") for a, size in
                                             [("a1", 10), ("a2", 20), ("a3", 30), ("a4", 40)]})

    def test_the_adder_gets_the_credit_not_the_merger_or_a_later_editor(self):
        r = self.repo
        r.git("checkout", "-q", "-b", "pr")
        r.solve("a1", ALICE)
        r.solve("a1", BOB, "// edited\n")
        r.git("checkout", "-q", "main")
        r.merge("pr")
        r.solve("a1", MAINTAINER, "// edited again\n")
        self.assertEqual(r.credits(), {"a1": "Alice"})

    def test_only_main_counts(self):
        self.repo.git("checkout", "-q", "-b", "pr")
        self.repo.solve("a1", ALICE)
        self.assertEqual(self.repo.credits(), {})

    def test_first_merged_keeps_a_function_solved_twice(self):
        r = self.repo
        r.git("branch", "second")
        r.git("checkout", "-q", "-b", "first")
        r.solve("a1", ALICE)
        r.git("checkout", "-q", "second")
        r.solve("a1", BOB)
        r.git("checkout", "-q", "main")
        r.merge("first")
        r.git("merge", "-q", "--no-ff", "-X", "theirs", "-m", "merge", "second")
        self.assertEqual(r.credits(), {"a1": "Alice"})

    def test_a_re_add_and_a_rename_start_again(self):
        r = self.repo
        r.solve("a1", ALICE)
        r.solve("a2", ALICE)
        (r.path / "src/game/a1.cpp").unlink()
        r.commit(MAINTAINER)
        r.solve("a1", BOB)
        r.git("mv", "src/game/a2.cpp", "src/game/a3.cpp")
        r.commit(BOB)
        self.assertEqual(r.credits(), {"a1": "bob", "a3": "bob"})

    def test_names_are_escaped_and_no_address_gets_out(self):
        r = Repo(self.tmp / "hostile", {"a1": (10, "<script>alert(1)</script>"), "a2": (20, "@NOTE@")})
        r.solve("a1", ('A"&\'B', "private.person@example.com"))
        r.solve("a2", ("leak@example.com", "leak@example.com"))
        out = board.build(r.path, self.tmp / "out")[0].read_text("utf-8")
        self.assertIn("A&quot;&amp;&#x27;B", out)
        self.assertIn("&lt;script&gt;", out)
        # the only script is the page's own, and the policy allows just that one
        self.assertEqual(out.count("<script"), 1)
        script = out.split("<script>")[1].split("</script>")[0]
        self.assertEqual(script, board.SCRIPT)
        digest = base64.b64encode(hashlib.sha256(script.encode("utf-8")).digest()).decode("ascii")
        self.assertIn(f"script-src 'sha256-{digest}';", out)
        # what a square's tag shows is escaped, and no square uses the browser's own tooltip
        self.assertIn('data-n="&lt;script&gt;', out)
        self.assertIn('data-w="Anonymous"', out)
        self.assertNotIn(" title=", out)
        self.assertNotIn("example.com", out)
        self.assertNotIn("users.noreply", out)
        self.assertIn("Anonymous", out)
        self.assertNotIn("<script>", board.who("<script>", None))

    def test_identity(self):
        self.assertEqual(board.person(*ALICE), (("github", "alice"), "Alice", "Alice"))
        self.assertEqual(board.person(*BOB)[2], "bob")
        for name in ("-x", "x-", "a--b", "a_b", "x" * 40, 'a"b', "name[bot]"):
            self.assertIsNone(board.person("N", f"{name}@users.noreply.github.com")[2], name)
        self.assertEqual(board.person("N\u202e", "n@example.com"), (("name", "N"), "N", None))

    def test_usernames_group_without_case_and_ties_share_a_rank(self):
        r = self.repo
        r.solve("a1", ALICE)
        r.solve("a3", ("x", "alice@users.noreply.github.com"))
        r.solve("a4", BOB)          # 40 bytes like Alice, but in one function
        functions = board.solved(r.path)[0]
        self.assertEqual([(x[0], x[2], x[3], x[4]) for x in board.ranking(functions)],
                         [(1, "alice", 2, 40), (2, "bob", 1, 40)])
        who = lambda user, size: {"who": (user, user, None), "size": size, "order": 0, "address": user}
        self.assertEqual([x[0] for x in board.ranking([who("a", 5), who("b", 5), who("c", 1)])], [1, 1, 3])

    def test_shallow_clone_fetches_the_history_or_fails(self):
        self.repo.solve("a1", ALICE)
        self.repo.solve("a1", BOB, "// edited\n")
        url = self.repo.path.as_uri()
        for name in ("fetches", "stuck"):
            subprocess.run(["git", "clone", "-q", "--depth", "1", url, str(self.tmp / name)],
                           check=True, capture_output=True)
        self.assertEqual({f["who"][1] for f in board.solved(self.tmp / "fetches")[0]}, {"Alice"})
        subprocess.run(["git", "-C", str(self.tmp / "stuck"), "remote", "set-url", "origin",
                        (self.tmp / "gone").as_uri()], check=True)
        with self.assertRaisesRegex(SystemExit, "shallow"):
            board.solved(self.tmp / "stuck")

    def test_by_size_rows(self):
        # edges: 16/17 and 2048/2049 fall in different ranges
        rows = board.size_rows([], [16, 17, 2048, 2049])
        self.assertEqual(rows,
                         [("1\u201316", 0, 1), ("17\u201332", 0, 1),
                          ("1,025\u20132,048", 0, 1), ("Over 2,048", 0, 1)])
        # a range with nothing solved, and empty ranges left out
        rows = board.size_rows([{"size": 16}], [16, 17])
        self.assertEqual(rows, [("1\u201316", 1, 1), ("17\u201332", 0, 1)])
        # rows add up to the page's totals
        r = Repo(self.tmp / "sizes", {a: (size, "") for a, size in
                 [("b1", 1), ("b2", 16), ("b3", 17), ("b4", 512), ("b5", 513), ("b6", 3000)]})
        r.solve("b2", ALICE)
        r.solve("b6", BOB)
        functions, total, _total_bytes, all_sizes = board.solved(r.path)
        rows = board.size_rows(functions, all_sizes)
        self.assertEqual(sum(done for _, done, _ in rows), len(functions))
        self.assertEqual(sum(n for _, _, n in rows), total)
        # the section renders on the page
        out = board.build(r.path, self.tmp / "out-sizes")[0].read_text("utf-8")
        self.assertIn("By size", out)
        self.assertIn("1 of 2", out)
        self.assertIn("0 of 1", out)
        self.assertNotIn("33\u201364", out)

    def test_topic_rules(self):
        c = lambda name, comment="", incs=(), code="": board.classify_topic("0xdead", name, comment, incs, code)
        self.assertEqual(c("AWorldTimeAndConditions::GetRainLogger"), "Weather and time")
        self.assertEqual(c("ATrainControllerCode::calcSingleSegment"), "Trains")
        self.assertEqual(c("AWorldTimeAndConditions::PoliceArrestTimeShift"), "Police")
        self.assertEqual(c("UAddictionComp::GetDataLevel"), "Addiction and tolerance")
        self.assertEqual(c("UHumanoidComponent::GetAddictionLevel"), "Addiction and tolerance")
        self.assertEqual(c("AWorldTimeAndConditions::GetFromSaveSpace"), "Saving")
        self.assertEqual(c("ATS_Manager::GetCurrentGameTime"), "Economy and contacts")
        self.assertEqual(c("UShiroBlueprint::SimpleGrid"), "Helpers and containers")
        self.assertEqual(c("", "", ["core.h", "types/FSetBitIterator.h"]), "Helpers and containers")
        self.assertEqual(c("", "Unknown_14045e5a0", ["core.h"]), "Unknown")
        self.assertEqual(board.classify_topic("0x14047f3a0", ""), "Drugs and body effects")

    def test_topics_add_up_and_render_escaped(self):
        r = Repo(self.tmp / "topics", {
            "a1": (10, "AWorldTimeAndConditions::GetSunPower"),
            "a2": (20, "ATS_Manager::AddMoneyToConnection"),
            "a3": (30, "ALockpickPuzzle::IsUnlocked"),
            "a4": (40, ""),
        })
        for a in ("a1", "a2", "a3"):
            r.solve(a, ALICE, f'// address: 0x{a}\n// name: {a}\n')
        functions, total, _bytes, _sizes = board.solved(r.path)
        data = board.topics(r.path, {f["address"] for f in functions})
        self.assertEqual(sum(len(v) for v in data.values()), total)
        self.assertEqual(sum(f["solved"] for v in data.values() for f in v), len(functions))
        by_topic = {t: [f["address"] for f in fs] for t, fs in data.items()}
        self.assertEqual(by_topic["Weather and time"], ["0xa1"])
        self.assertEqual(by_topic["Economy and contacts"], ["0xa2"])
        self.assertEqual(by_topic["Lockpicking"], ["0xa3"])
        self.assertEqual(by_topic["Unknown"], ["0xa4"])
        out = board.build(r.path, self.tmp / "out-topics")[0].read_text("utf-8")
        self.assertIn("Progress by topic", out)
        self.assertIn("approximate grouping", out)
        self.assertIn("Unknown", out)
        self.assertIn("3 of 4", out)
        self.assertIn("a1", out)
        self.assertIn("Not solved yet", out)
        # hostile name in a topic list is escaped
        r2 = Repo(self.tmp / "topics-esc", {"a1": (10, "<b>&</b>")})
        r2.solve("a1", ALICE, "// x\n")
        out2 = board.build(r2.path, self.tmp / "out-topics-esc")[0].read_text("utf-8")
        self.assertIn("&lt;b&gt;&amp;&lt;/b&gt;", out2)
        self.assertNotIn("<b>&</b>", out2)

    def test_equivalent_has_its_own_count_and_never_adds_to_matched(self):
        r = self.repo
        draft = "// a1 draft\n"
        r.write("attempts/a1.cpp", draft)
        digest = hashlib.sha256(draft.encode("utf-8")).hexdigest()
        r.write("attempts/a1.equiv",
                f"address: 0xa1\nfunction: x\nstate: confirmed\ndraft: attempts/a1.cpp\n"
                f"revision: 98750a3\nauthor: first agent\nreviewer: second agent\n"
                f"draft-sha256: {digest}\ninputs-sha256: {'a' * 64}\nresult-sha256: {'b' * 64}\n"
                f"differences:\n- one register differs\n")
        r.commit(ALICE)
        eq = board.equivalents(r.path, set())
        self.assertEqual(eq, {"confirmed": ["a1"], "candidates": []})
        out = board.build(r.path, self.tmp / "out-equiv")[0].read_text("utf-8")
        self.assertIn("0 of 4", out)
        self.assertIn("1</b> confirmed equivalent", out)
        self.assertNotIn("1 of 4", out)
        # same author as reviewer is not confirmed
        r.write("attempts/a1.equiv",
                f"address: 0xa1\nfunction: x\nstate: confirmed\ndraft: attempts/a1.cpp\n"
                f"revision: 98750a3\nauthor: first agent\nreviewer: first agent\n"
                f"draft-sha256: {digest}\ninputs-sha256: {'a' * 64}\nresult-sha256: {'b' * 64}\n"
                f"differences:\n- one register differs\n")
        r.commit(ALICE)
        self.assertEqual(board.equivalents(r.path, set()), {"confirmed": [], "candidates": []})

    def test_an_empty_project_still_builds(self):
        out = board.build(self.repo.path, self.tmp / "out")[0].read_text("utf-8")
        self.assertIn("0 of 4", out)
        self.assertIn("Nothing solved yet.", out)
        # every picture the page points at is written next to it
        pictures = set(re.findall(r"img/[\w-]+\.jpg", out))
        self.assertTrue(pictures)
        for name in pictures:
            self.assertTrue((self.tmp / "out" / name).is_file(), name)


if __name__ == "__main__":
    unittest.main()
