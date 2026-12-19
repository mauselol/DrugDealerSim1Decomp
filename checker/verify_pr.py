#!/usr/bin/env python3
"""
verify_pr.py - CI gate for pull requests (runs in GitHub Actions, no game exe needed).

It cannot re-derive original bytes (the game executable is never in the repo), but it
independently checks that a submission is well-formed and self-consistent:

  - results*.csv rows have the exact columns and valid values
  - a `verified` row has either byte_match=yes, or byte_match=no with notes that
    start with SEMANTIC: (the same hard rule as merge_results.py)
  - byte_match=yes rows really have orig_hex == cand_hex (a claimed exact match
    must show identical bytes)
  - first_diff points at a byte that actually differs (when bytes differ)
  - no duplicate addresses inside the PR
  - no row downgrades an address already byte-verified in the tracker
  - the PR does not modify tracker/ by hand
  - the PR does not add game binaries / archives / keys

Usage: python checker/verify_pr.py --base origin/main [--root .]
Exit code 0 = ok, 1 = refused (prints every reason).
"""
import argparse
import csv
import subprocess
import sys
from pathlib import Path

COLS = ["addr", "size", "name", "status", "byte_match", "solver", "model",
        "orig_hex", "cand_hex", "first_diff", "cause", "notes"]
FORBIDDEN = {".exe", ".dll", ".lib", ".obj", ".bin", ".pak", ".uasset", ".uexp",
             ".sav", ".zip", ".rar", ".7z", ".key"}


def canon(s):
    s = (s or "").strip().lower()
    try:
        return f"0x{int(s, 16):x}"
    except ValueError:
        return ""


def base_tracker(base):
    try:
        out = subprocess.run(["git", "show", f"{base}:tracker/functions.csv"],
                             capture_output=True, text=True, check=True).stdout
    except subprocess.CalledProcessError:
        return {}
    rows = list(csv.DictReader(out.splitlines()))
    return {canon(r["address"]): r for r in rows}


def changed_files(base):
    out = subprocess.run(["git", "diff", "--name-only", f"{base}...HEAD"],
                         capture_output=True, text=True).stdout
    return [l.strip() for l in out.splitlines() if l.strip()]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default="origin/main")
    ap.add_argument("--root", default=".")
    a = ap.parse_args(argv)
    root = Path(a.root)
    problems = []
    tracker = base_tracker(a.base)

    files = changed_files(a.base)
    for f in files:
        low = f.lower()
        if low.startswith("tracker/"):
            problems.append(f"{f}: tracker files must not be edited by hand (use the merge gate)")
        if Path(low).suffix in FORBIDDEN:
            problems.append(f"{f}: forbidden file type (game binary/archive/key) - never commit these")
        if low.endswith("dashboard.html"):
            problems.append(f"{f}: dashboard.html is generated and must not be committed")

    seen = {}
    n_rows = 0
    for p in sorted(root.rglob("results*.csv")):
        if "tracker" in p.parts or ".git" in p.parts:
            continue
        try:
            rows = list(csv.DictReader(open(p, encoding="utf-8-sig")))
        except Exception as e:
            problems.append(f"{p}: unreadable ({e})")
            continue
        if rows:
            missing = [c for c in COLS if c not in rows[0]]
            if missing:
                problems.append(f"{p}: missing columns {missing} (have {list(rows[0].keys())})")
                continue
        for i, r in enumerate(rows, 2):
            n_rows += 1
            where = f"{p}:{i}"
            addr = canon(r.get("addr"))
            if not addr:
                problems.append(f"{where}: bad addr {r.get('addr')!r}")
                continue
            if addr in seen:
                problems.append(f"{where}: duplicate address {addr} (also {seen[addr]})")
            seen[addr] = where
            status = (r.get("status") or "").strip().lower()
            bm = (r.get("byte_match") or "").strip().lower()
            notes = (r.get("notes") or "").strip()
            orig = (r.get("orig_hex") or "").strip().lower()
            cand = (r.get("cand_hex") or "").strip().lower()
            if status not in ("verified", "failed"):
                problems.append(f"{where}: status must be verified or failed, got {status!r}")
            if bm not in ("yes", "no"):
                problems.append(f"{where}: byte_match must be yes or no, got {bm!r}")
            if status == "verified" and bm == "no" and not notes.upper().startswith("SEMANTIC"):
                problems.append(f"{where}: verified with byte_match=no requires notes starting with SEMANTIC:")
            if bm == "yes" and orig and cand and orig != cand:
                problems.append(f"{where}: byte_match=yes but orig_hex != cand_hex")
            for label, hx in (("orig_hex", orig), ("cand_hex", cand)):
                if hx:
                    try:
                        bytes.fromhex(hx)
                    except ValueError:
                        problems.append(f"{where}: {label} is not valid hex")
            if orig and cand and orig != cand:
                try:
                    o, c = bytes.fromhex(orig), bytes.fromhex(cand)
                    fd = int(r.get("first_diff") or "0", 0)
                    if fd < min(len(o), len(c)) and o[fd] == c[fd]:
                        problems.append(f"{where}: first_diff 0x{fd:x} does not point at a differing byte")
                except (ValueError, TypeError):
                    problems.append(f"{where}: first_diff not parseable")
            old = tracker.get(addr)
            if old and (old.get("byte_match") or "").lower() == "yes" and bm != "yes" and status == "verified":
                problems.append(f"{where}: would downgrade byte-verified {addr} to a semantic row")

    print(f"checked {n_rows} results rows in {len(files)} changed files")
    if problems:
        print(f"\nREFUSED - {len(problems)} problem(s):")
        for p in problems:
            print("  - " + p)
        return 1
    print("PR GATE OK")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
