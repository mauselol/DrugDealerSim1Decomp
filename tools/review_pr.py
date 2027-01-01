#!/usr/bin/env python3
"""Maintainers only: check a pull request with OUR checker, never with the one in the pull request.

  python tools/review_pr.py 12          a pull request number
  python tools/review_pr.py some-branch a local branch or commit
  python tools/review_pr.py --notes BASE [HEAD]   check handover notes only (CI, no game needed)

Run it from an up-to-date main with the game set up (without the game, constants, call targets and an
equivalent record's unwind data cannot be checked). Exit code 0 means everything automatic passed; a
person or agent must still read the code. Merge only the commit printed at the end.
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
import dds  # noqa: E402

REPO = "https://github.com/mauselol/DrugDealerSim1Decomp.git"
ALLOWED = re.compile(r"src/game/[0-9a-f]+\.cpp|src/include/(types|methods)/\w+\.h|attempts/[0-9a-f]+\.(?:cpp|equiv|md)")


def git(*args, cwd=ROOT, ok=True):
    # The trial merge is thrown away, but git still wants a name for it.
    r = subprocess.run(["git", "-c", "core.hooksPath=/dev/null", "-c", "user.name=review", "-c", "user.email=review", *args],
                       cwd=cwd, capture_output=True,
                       text=True, encoding="utf-8", errors="replace")
    if ok and r.returncode:
        dds.die(r.stderr.strip() or r.stdout.strip())
    return r.stdout.strip() if ok else r.returncode


def lost_lines(old, new):
    """Lines of a shared header that are gone, moved or commented out. Only unknown_ blocks may be split."""
    def known(text):
        lines = (" ".join(line.split()) for line in dds.strip(text).splitlines())
        return [x for x in lines if x and not re.fullmatch(r"uint8 unknown_\w+\[\w+\];", x)]
    rest = iter(known(new))
    return [line for line in known(old) if line not in rest]


def worse_attempts(base, tree, attempts):
    """A pull request may only add an attempt that works, or replace one with a closer one. Run after verify."""
    funcs, game, out = dds.functions(), dds.load_game(), []
    for action, path in attempts:
        with dds.symbol_warnings(False):
            new = dds.check_file(tree / path, funcs, game)
        if not new.score:
            out.append(f"{path}: not a usable attempt: {new.status}")
        elif action != "A":
            with tempfile.TemporaryDirectory() as tmp:
                before = Path(tmp) / Path(path).name
                before.write_text(git("show", f"{base}:{path}"), "utf-8")
                with dds.symbol_warnings(False):
                    old = dds.check_file(before, funcs, game)
            if old.score and new.score <= old.score:
                out.append(f"{path}: not closer than the attempt on main ({new.summary}; was {old.summary})")
    return out


ATTEMPT_CPP = re.compile(r"attempts/([0-9a-f]+)\.cpp")
ATTEMPT_MD = re.compile(r"attempts/([0-9a-f]+)\.md")


def note_requirement_problems(tree, status_paths):
    """Changed or new saved attempts need an updated, filled-in handover note in the same PR."""
    problems, changed_attempts, changed_notes = [], [], set()
    for action, path in status_paths:
        if action not in ("A", "M"):
            continue
        if m := ATTEMPT_CPP.fullmatch(path):
            changed_attempts.append((m[1], path))
        elif m := ATTEMPT_MD.fullmatch(path):
            changed_notes.add(m[1])
    for addr, path in changed_attempts:
        note_rel = f"attempts/{addr}.md"
        if not (tree / note_rel).is_file():
            problems.append(f"{note_rel}: missing required handover note for {path}; "
                            f"add the {note_rel} that save creates and fill in every TODO")
        elif addr not in changed_notes:
            problems.append(f"{note_rel}: not updated in this pull request for the changed {path}; "
                            f"update {note_rel} with what changed, what was tried and what comes next")
    for addr in sorted(changed_notes):
        note_rel = f"attempts/{addr}.md"
        note_file = tree / note_rel
        if not note_file.is_file():
            continue
        try:
            text = note_file.read_text("utf-8-sig")
        except UnicodeDecodeError:
            problems.append(f"{note_rel}: BAD FILE not UTF-8")
            continue
        plain = re.sub(r"(?m)^#[ \t]+", "", text)
        problems += [f"{note_rel}: REFUSED {b}" for b in dds.tricks(plain, missing_ok=True)]
        problems += [f"{note_rel}: {b}" for b in dds.note_problems(text, int(addr, 16))]
    return problems


def notes_only(base, head="HEAD", root=ROOT):
    """CI check without the game: compare changed attempts and notes with a base revision."""
    lines = git("diff", "--name-status", "--no-renames", base, head, cwd=root).splitlines()
    status_paths = []
    for line in lines:
        parts = line.split("\t")
        if len(parts) >= 2 and parts[0]:
            status_paths.append((parts[0][0], parts[-1]))
    problems = note_requirement_problems(Path(root), status_paths)
    for p in problems:
        print("PROBLEM", p)
    print("OK, notes complete" if not problems else f"{len(problems)} handover note problems")
    return 1 if problems else 0


def main(what):
    if git("status", "--porcelain", "--untracked-files=no"):
        dds.die("this copy has unsaved changes, so its checker can't be trusted")
    git("fetch", "-q", REPO, "main")
    base = git("rev-parse", "FETCH_HEAD")
    if git("rev-parse", "HEAD") != base:
        dds.die("this copy is not the same as main on GitHub")
    if what.isdigit():
        git("fetch", "-q", REPO, f"pull/{what}/head")
        what = "FETCH_HEAD"
    head = git("rev-parse", "--verify", what + "^{commit}")
    problems, changed, attempts, warnings, touched = [], [], [], [], set()
    with tempfile.TemporaryDirectory() as tmp:
        tree = Path(tmp) / "tree"
        git("worktree", "add", "-q", "--detach", str(tree), base)
        try:
            if git("merge", "-q", "--no-commit", "--no-ff", head, cwd=tree, ok=False):
                dds.die("does not merge cleanly with main; ask for an update")
            status_paths = []
            for line in git("diff", "--cached", "--raw", "--no-renames", base, cwd=tree).splitlines():
                info, path = line.split("\t", 1)
                mode, action = info.split()[1], info.split()[4]
                status_paths.append((action, path))
                print(action, path)
                if mode == "100644":
                    touched.add(path)
                if path.startswith("attempts/") and ALLOWED.fullmatch(path) and action == "D":
                    if not (tree / "src" / "game" / f"{Path(path).stem}.cpp").is_file():
                        problems.append(f"{path}: deletes the attempt record of a function that is not solved")
                elif not ALLOWED.fullmatch(path) or mode != "100644":
                    problems.append(f"{path}: not a normal solved-function change, needs a careful look by hand")
                elif path.startswith("attempts/") and path.endswith(".cpp"):
                    attempts.append((action, path))
                elif path.startswith("attempts/"):
                    # Checked by verify below with the game; they never raise the matched number.
                    if path.endswith(".equiv"):
                        print(f"NOTE {path}: the game check below compares unwind data; "
                              "read the differences and the reviewer yourself")
                elif path.startswith("src/game/") and action != "A":
                    problems.append(f"{path}: changes a solved file, needs a careful look by hand")
                elif action != "A":
                    changed.append(path)
            for path in changed:
                old, new = git("show", f"{base}:{path}"), (tree / path).read_text("utf-8", errors="replace")
                problems += [f"{path}: changes something already known: {line}" for line in lost_lines(old, new)]
            problems += note_requirement_problems(tree, status_paths)
            warnings = [f for f in dds.quality_findings(tree / "src") if f[0] in touched]
            if not problems:
                dds.SRC = tree / "src"
                if dds.cmd_verify(type("Args", (), {"ci": False})):
                    problems.append("the checker found problems")
                else:
                    problems += worse_attempts(base, tree, attempts)
        finally:
            git("worktree", "remove", "--force", str(tree))
    for path, number, kind, text in warnings:  # advice: never part of the result
        print(f"WARNING {path}:{number}: {kind}: {text}")
    for p in problems:
        print("PROBLEM", p)
    print(f"{'NOT OK' if problems else 'OK, now read the code'}: {head}")
    return 1 if problems else 0


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--notes":
        sys.exit(notes_only(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else "HEAD"))
    sys.exit(main(sys.argv[1]))