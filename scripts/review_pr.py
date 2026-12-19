#!/usr/bin/env python3
"""
review_pr.py - Local review of a submitted pull request.

Unlike checker/verify_pr.py (the GitHub CI gate, which only checks that a
submission is well-formed and self-consistent because the game is never in CI),
this script re-derives the bytes on a machine that has the game EXE: it fetches
the PR, finds every submitted results row, compiles the PR's source against the
function's pack with check.py, and compares the outcome with what the row claims.

Usage:
    python scripts/review_pr.py 12                  # fetch refs/pull/12/head and review
    python scripts/review_pr.py --branch my-branch  # review an already-fetched branch
    python scripts/review_pr.py 12 --json            # machine-readable verdicts
    python scripts/review_pr.py 12 --prove           # also run prove.py on semantic rows

Run it from (or point --repo at) the git clone, e.g.:
    python scripts/review_pr.py 12 --repo C:\\drugdealersimdecomp\\public-repo
"""
import argparse
import csv
import json
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
CHECK_PY = HERE / "check.py"
PROVE_PY = HERE / "prove.py"
GEN_PACKS_PY = HERE / "generate_packs.py"


def git(*args, repo=".", check=True):
    r = subprocess.run(["git", "-C", str(repo)] + list(args),
                       capture_output=True, text=True)
    if check and r.returncode != 0:
        raise SystemExit(f"git {' '.join(args)} failed: {r.stderr.strip()}")
    return r.stdout


def canon_addr(s):
    s = (s or "").strip().lower()
    try:
        return f"0x{int(s, 16):x}"
    except ValueError:
        return ""


def norm_hex(s):
    return "".join((s or "").split()).lower()


def is_repo(repo):
    r = subprocess.run(["git", "-C", str(repo), "rev-parse", "--git-dir"],
                       capture_output=True, text=True)
    return r.returncode == 0


def fetch_pr(repo, pr):
    local = f"review-pr-{pr}"
    git("fetch", "origin", f"refs/pull/{pr}/head:{local}", "--force", repo=repo)
    return local


def tree_files(repo, ref):
    return [l for l in git("ls-tree", "-r", "--name-only", ref, repo=repo).splitlines() if l]


def changed_files(repo, base, ref):
    return [l for l in git("diff", "--name-only", f"{base}...{ref}", repo=repo).splitlines() if l]


def collect_rows(repo, ref):
    """Every row of every results*.csv in the PR tree."""
    rows = []
    for f in tree_files(repo, ref):
        name = Path(f).name.lower()
        if not (name.startswith("results") and name.endswith(".csv")):
            continue
        content = git("show", f"{ref}:{f}", repo=repo)
        for i, r in enumerate(csv.DictReader(content.splitlines()), 2):
            r["_file"] = f
            r["_line"] = i
            rows.append(r)
    return rows


def find_source(tree, files, addr):
    """Locate the .cpp a results row refers to (by address in the file name)."""
    h = addr[2:].lower()
    cpp = [f for f in tree if f.lower().endswith(".cpp")]
    cands = [f for f in cpp if h in Path(f).name.lower()]
    if not cands:
        return None
    changed = set(files)

    def rank(f):
        n = Path(f).name.lower()
        return (f not in changed,
                "src/practice" not in f.replace("\\", "/"),
                not n.startswith(f"{h}_" ),
                len(f))
    return sorted(cands, key=rank)[0]


def run_check(source, pack_dir):
    cmd = [sys.executable, str(CHECK_PY), str(source), "--pack", str(pack_dir), "--json"]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=600, cwd=ROOT)
    try:
        return json.loads(r.stdout.strip())
    except json.JSONDecodeError:
        return {"status": "ERROR", "reason": (r.stdout or r.stderr)[:300], "diff_bytes": 0}


def run_prove(addr, pack_dir):
    cmd = [sys.executable, str(PROVE_PY), addr, "--pack", str(pack_dir), "--json"]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=900, cwd=ROOT)
    try:
        out = json.loads(r.stdout.strip())
    except json.JSONDecodeError:
        out = {"status": "ERROR", "reason": (r.stdout or r.stderr)[:300]}
    out["_exit"] = r.returncode
    return out


def ensure_pack(addr):
    pack_dir = ROOT / "packs" / "main" / addr
    if pack_dir.exists():
        return pack_dir, None
    r = subprocess.run([sys.executable, str(GEN_PACKS_PY), "--addrs", addr],
                       capture_output=True, text=True, timeout=600, cwd=ROOT)
    if r.returncode != 0 or not pack_dir.exists():
        detail = (r.stdout or r.stderr or "").strip().splitlines()
        return None, detail[-1] if detail else "pack generation failed"
    return pack_dir, None


def review_row(repo, ref, tree, files, row, prove):
    addr = canon_addr(row.get("addr"))
    status = (row.get("status") or "").strip().lower()
    bm = (row.get("byte_match") or "").strip().lower()
    notes = (row.get("notes") or "").strip()
    where = f"{row['_file']}:{row['_line']}"

    v = {"addr": addr, "where": where, "row_status": status,
         "row_byte_match": bm, "model": row.get("model") or "",
         "check": None, "prove": None, "problems": [], "verdict": ""}

    if not addr:
        v["problems"].append(f"bad addr {row.get('addr')!r}")
        v["verdict"] = "BAD ROW"
        return v

    if status == "failed":
        v["verdict"] = "LOGGED FAILURE (nothing to verify)"
        return v

    pack_dir, err = ensure_pack(addr)
    if not pack_dir:
        v["problems"].append(f"no pack: {err}")
        v["verdict"] = "NO PACK"
        return v

    src = find_source(tree, files, addr)
    if not src:
        fallback = pack_dir / "starter.cpp"
        if not fallback.exists():
            v["problems"].append("no source file found for this address in the PR tree")
            v["verdict"] = "NO SOURCE"
            return v
        src = str(fallback)
        v["note"] = "source not in PR tree - used local pack starter.cpp"
    v["source"] = src

    best_file = pack_dir / "best_attempts.json"
    best_before = best_file.read_text(encoding="utf-8") if best_file.exists() else None
    try:
        source = Path(src)
        if not source.is_absolute():
            source = Path(repo) / src
        result = run_check(source, pack_dir)
        v["check"] = {"status": result.get("status"), "reason": result.get("reason", ""),
                      "diff_bytes": result.get("diff_bytes", 0)}
        if result.get("status") in ("LINT_REFUSED", "COMPILE_ERROR"):
            v["problems"].append(f"check: {result.get('status')}: {result.get('reason', '')}")

        # Row self-consistency against the pack's real original bytes.
        orig_bin = pack_dir / "original.bin"
        pack_hex = orig_bin.read_bytes().hex() if orig_bin.exists() else ""
        row_orig = norm_hex(row.get("orig_hex"))
        row_cand = norm_hex(row.get("cand_hex"))
        if row_orig and pack_hex and row_orig != pack_hex:
            v["problems"].append("row orig_hex does not match the pack's original.bin")
        if row.get("size") and orig_bin.exists() and str(len(orig_bin.read_bytes())) != str(row.get("size")).strip():
            v["problems"].append(f"row size {row.get('size')} != original size {len(orig_bin.read_bytes())}")

        cand_bin = source.with_suffix(".cand.bin")
        cand_hex = cand_bin.read_bytes().hex() if cand_bin.exists() else ""
        if row_cand and cand_hex and row_cand != cand_hex:
            v["problems"].append("row cand_hex does not match the compiled candidate")
        if bm == "yes" and row_orig and row_cand and row_orig != row_cand:
            v["problems"].append("row claims byte_match=yes but orig_hex != cand_hex")

        st = result.get("status")
        if status == "verified" and bm == "yes":
            if st != "MATCH":
                v["problems"].append(f"row claims byte match but check says {st}")
                v["verdict"] = f"REFUTED BY CHECK ({st})"
            else:
                v["verdict"] = "MATCH CONFIRMED"
        elif status == "verified" and bm == "no":
            if not notes.upper().startswith("SEMANTIC"):
                v["problems"].append("semantic row notes must start with SEMANTIC:")
            if prove:
                pr = run_prove(addr, pack_dir)
                v["prove"] = {"status": pr.get("status"), "exit": pr.get("_exit")}
                if pr.get("_exit") == 0:
                    v["verdict"] = "SEMANTIC CONFIRMED"
                else:
                    v["problems"].append(f"prove.py: {pr.get('status')} {pr.get('reason', '')}".strip())
                    v["verdict"] = "SEMANTIC NOT PROVEN"
            else:
                v["verdict"] = "SEMANTIC (unproven - rerun with --prove)"
        else:
            v["problems"].append(f"unexpected row status/byte_match {status}/{bm}")
            v["verdict"] = "BAD ROW"
    finally:
        if best_before is not None:
            best_file.write_text(best_before, encoding="utf-8")

    if v["problems"] and not v["verdict"].startswith(("REFUTED", "SEMANTIC", "BAD")):
        v["verdict"] = "PROBLEMS"
    return v


def main(argv):
    ap = argparse.ArgumentParser(description="Locally review a submitted PR by re-verifying its functions")
    ap.add_argument("pr", nargs="?", type=int, help="PR number (fetches refs/pull/<n>/head)")
    ap.add_argument("--branch", help="Review an already-fetched branch instead of a PR number")
    ap.add_argument("--repo", default=".", help="Path to the git clone (default: cwd)")
    ap.add_argument("--base", default="origin/main", help="Base ref for the changed-files diff")
    ap.add_argument("--prove", action="store_true", help="Run prove.py for semantic rows (slow)")
    ap.add_argument("--json", action="store_true", help="JSON output")
    args = ap.parse_args(argv)

    repo = Path(args.repo).resolve()
    if not is_repo(repo):
        print(f"error: {repo} is not a git repository (use --repo)", file=sys.stderr)
        return 2
    if not args.pr and not args.branch:
        print("error: give a PR number or --branch", file=sys.stderr)
        return 2

    ref = args.branch or fetch_pr(repo, args.pr)
    files = changed_files(repo, args.base, ref)
    tree = tree_files(repo, ref)
    rows = collect_rows(repo, ref)

    if not rows:
        out = {"pr": args.pr, "ref": ref, "rows": [], "ok": True,
               "note": "no results rows in the PR (claim-only?)"}
        print(json.dumps(out, indent=2) if args.json else
              f"{ref}: no results rows in the PR (claim-only?) - nothing to verify")
        return 0

    # Materialize the PR tree so sources see their real relative paths.
    tmp = tempfile.mkdtemp(prefix="dds-review-")
    wt = Path(tmp) / "tree"
    git("worktree", "add", "--detach", str(wt), ref, repo=repo)
    try:
        verdicts = []
        for row in rows:
            v = review_row(wt, ref, tree, files, row, args.prove)
            verdicts.append(v)
            if not args.json:
                mark = "OK  " if not v["problems"] else "FAIL"
                print(f"  [{mark}] {v['addr']:<12} {v['row_status']:<9} {v['verdict']}")
                if v.get("note"):
                    print(f"         note: {v['note']}")
                for p in v["problems"]:
                    print(f"         - {p}")
    finally:
        subprocess.run(["git", "-C", str(repo), "worktree", "remove", "--force", str(wt)],
                       capture_output=True, text=True)
        subprocess.run(["git", "-C", str(repo), "worktree", "prune"],
                       capture_output=True, text=True)

    ok = all(not v["problems"] for v in verdicts)
    out = {"pr": args.pr, "ref": ref, "rows": verdicts, "ok": ok}
    if args.json:
        print(json.dumps(out, indent=2))
    else:
        print(f"\n{len(verdicts)} row(s) reviewed - {'ALL CONSISTENT' if ok else 'PROBLEMS FOUND'}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
