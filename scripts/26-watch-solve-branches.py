#!/usr/bin/env python3
"""
26-watch-solve-branches.py - watcher that merges finished solver branches.

Every run:
  1. git fetch origin (public repo)
  2. for each origin/solve/* branch not yet processed:
     - check out into a temporary worktree
     - run checker/verify_pr.py (refuses tracker edits, binaries, malformed rows,
       duplicates, downgrades, unproven "verified" claims)
     - if OK: merge its results*.csv into BOTH trackers (public repo copy and the
       live project tracker), copy its cpp files into src/practice, regenerate the
       dashboard, commit and push the public repo
  3. record every processed branch sha in watcher/merged-branches.txt

Usage: python scripts/26-watch-solve-branches.py [--dry-run]
"""
import argparse
import shutil
import subprocess
import sys
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = ROOT / "public-repo"
STATE = ROOT / "watcher" / "merged-branches.txt"
LOG = ROOT / "watcher" / "watcher.log"
PY = sys.executable


def log(msg):
    line = f"[{datetime.now():%Y-%m-%d %H:%M}] {msg}"
    print(line)
    STATE.parent.mkdir(exist_ok=True)
    with open(LOG, "a", encoding="utf-8") as fh:
        fh.write(line + "\n")


def run(cmd, cwd=REPO, check=True):
    r = subprocess.run(cmd, cwd=str(cwd), capture_output=True, text=True)
    if check and r.returncode != 0:
        raise RuntimeError(f"{' '.join(map(str, cmd))} failed: {r.stdout[-500:]} {r.stderr[-500:]}")
    return r


def load_state():
    if STATE.exists():
        return {l.split()[0] for l in STATE.read_text(encoding="utf-8").splitlines() if l.strip()}
    return set()


def save_state(shas):
    STATE.parent.mkdir(exist_ok=True)
    STATE.write_text("\n".join(sorted(shas)) + "\n", encoding="utf-8")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    run(["git", "fetch", "origin", "--prune"])
    refs = run(["git", "for-each-ref", "refs/remotes/origin/solve",
                "--format=%(refname:short) %(objectname)"]).stdout.splitlines()
    state = load_state()
    todo = []
    for line in refs:
        ref, sha = line.split()
        if sha not in state:
            todo.append((ref, sha))
    if not todo:
        log("nothing new")
        return 0

    for ref, sha in todo:
        tmp = ROOT / "watcher" / "worktree"
        if tmp.exists():
            run(["git", "worktree", "remove", "--force", str(tmp)], check=False)
            shutil.rmtree(tmp, ignore_errors=True)
        run(["git", "worktree", "add", "--detach", str(tmp), sha])
        try:
            gate = run([PY, str(REPO / "checker" / "verify_pr.py"), "--base", "origin/main",
                        "--root", str(tmp)], cwd=tmp, check=False)
            if gate.returncode != 0:
                log(f"REFUSED {ref} {sha[:10]}: {gate.stdout.strip().splitlines()[-3:]}")
                state.add(sha)
                continue
            if a.dry_run:
                log(f"would merge {ref} {sha[:10]} (dry-run)")
                continue
            # merge into the public repo tracker and the live tracker
            run([PY, str(REPO / "checker" / "merge_results.py"), "--root", str(tmp)])
            run([PY, str(ROOT / "checker" / "merge_results.py"), "--root", str(tmp)])
            # promote cpp sources
            copied = 0
            for cpp in tmp.rglob("*.cpp"):
                if ".git" in cpp.parts:
                    continue
                dst = ROOT / "src" / "practice" / cpp.name
                if not dst.exists():
                    shutil.copy2(cpp, dst)
                    shutil.copy2(cpp, REPO / "src" / "practice" / cpp.name)
                    copied += 1
            run([PY, str(ROOT / "checker" / "dashboard.py")], check=False)
            run([PY, str(REPO / "checker" / "dashboard.py")], cwd=REPO, check=False)
            run(["git", "add", "-A"])
            run(["git", "-c", "user.name=rethiocantalt",
                 "-c", "user.email=rethiocantalt@users.noreply.github.com",
                 "commit", "-m", f"Merge solver branch {ref}"], check=False)
            run(["git", "push", "origin", "main"])
            log(f"MERGED {ref} {sha[:10]} (cpp promoted: {copied})")
            state.add(sha)
        except Exception as e:
            log(f"ERROR {ref} {sha[:10]}: {e}")
            state.add(sha)
        finally:
            save_state(state)
            run(["git", "worktree", "remove", "--force", str(tmp)], check=False)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
