#!/usr/bin/env python3
"""
verify_pr.py - Verify a PR's changes against the tracker.
Checks: function solves correctly, standards pass, tracker updated.
"""
import argparse
import csv
import json
import os
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Optional

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
TRACKER_CSV = ROOT / "tracker" / "functions.csv"
CLAIMS_CSV = ROOT / "claims" / "claims.csv"


def run_cmd(cmd: List[str], cwd: Path = None) -> tuple[int, str, str]:
    print(f"  $ {' '.join(cmd)}")
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=cwd)
    if result.stdout:
        print(f"  stdout: {result.stdout[:500]}")
    if result.stderr:
        print(f"  stderr: {result.stderr[:500]}")
    return result.returncode, result.stdout, result.stderr


def get_changed_files() -> List[str]:
    """Get files changed in this PR."""
    # Get base commit
    result = subprocess.run(
        ["git", "merge-base", "origin/main", "HEAD"],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        return []
    base = result.stdout.strip()
    
    result = subprocess.run(
        ["git", "diff", "--name-only", base, "HEAD"],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        return []
    return [f.strip() for f in result.stdout.splitlines() if f.strip()]


def get_pr_info(pr_number: str) -> Dict:
    """Get PR info using gh CLI or fallback."""
    try:
        result = subprocess.run(
            ["gh", "pr", "view", pr_number, "--json", "title,body"],
            capture_output=True, text=True, timeout=30
        )
        if result.returncode == 0:
            return json.loads(result.stdout)
    except FileNotFoundError:
        pass
    except Exception:
        pass
    # Fallback: try to get from env (for CI)
    return {
        "title": os.environ.get("PR_TITLE", ""),
        "body": os.environ.get("PR_BODY", "")
    }


def verify_function_solve(addr: str) -> bool:
    """Verify a function solve by running check.py."""
    pack_dir = ROOT / "packs" / "main" / addr
    if not pack_dir.exists():
        print(f"  No pack found for {addr}")
        return False
    
    starter = pack_dir / "starter.cpp"
    if not starter.exists():
        print(f"  No starter.cpp for {addr}")
        return False
    
    code, out, err = run_cmd([
        sys.executable, str(HERE / "check.py"),
        str(starter),
        "--pack", str(pack_dir),
        "--json"
    ])
    
    if code == 0 and "MATCH" in out:
        print(f"  {addr}: MATCH")
        return True
    elif code == 4 and "EQUIVALENT" in out:
        print(f"  {addr}: EQUIVALENT (regalloc)")
        return True
    else:
        print(f"  {addr}: FAILED - {out.strip()}")
        return False


def verify_standards() -> bool:
    """Run ddscheck.py lint on all changed source files."""
    changed = get_changed_files()
    cpp_files = [f for f in changed if f.endswith(('.cpp', '.h', '.hpp')) and 'src/' in f]
    
    if not cpp_files:
        print("  No C++ source files changed")
        return True
    
    all_ok = True
    for f in cpp_files:
        code, out, err = run_cmd([
            sys.executable, str(HERE / "checker" / "ddscheck.py"),
            "lint", f
        ])
        if code != 0:
            print(f"  Lint FAILED for {f}: {out.strip()}")
            all_ok = False
        else:
            print(f"  Lint OK: {f}")
    
    return all_ok


def verify_tracker_update(addr: str) -> bool:
    """Check if tracker.csv has been updated for this address."""
    if not TRACKER_CSV.exists():
        print(f"  Tracker not found: {TRACKER_CSV}")
        return False
    
    with open(TRACKER_CSV, encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            if row.get("address", "").lower() == addr.lower():
                status = row.get("status", "")
                if status in ("verified", "verified_semantic"):
                    print(f"  Tracker updated for {addr}: {status}")
                    return True
                else:
                    print(f"  Tracker not verified for {addr}: {status}")
                    return False
    
    print(f"  Address {addr} not in tracker")
    return False


def main():
    ap = argparse.ArgumentParser(description="Verify PR changes")
    ap.add_argument("--json", action="store_true", help="JSON output")
    args = ap.parse_args()

    # Get PR info
    pr_number = os.environ.get("PR_NUMBER", "unknown")
    
    # Find claimed addresses from PR title
    pr_info = get_pr_info(pr_number)
    title = pr_info.get("title", "")
    body = pr_info.get("body", "")
    
    if not title.startswith("CLAIM: "):
        print(f"PR title not a claim: {title}")
        sys.exit(1)
    
    addr = title[7:].strip()
    
    print(f"Verifying PR #{pr_number} for {addr}")
    
    results = {
        "pr_number": pr_number,
        "address": addr,
        "checks": {}
    }
    
    # 1. Verify function solve
    print("\n1. Verifying function solve...")
    results["checks"]["function_solve"] = verify_function_solve(addr)
    
    # 2. Verify standards
    print("\n2. Verifying standards...")
    results["checks"]["standards"] = verify_standards()
    
    # 3. Verify tracker update
    print("\n3. Verifying tracker update...")
    results["checks"]["tracker_update"] = verify_tracker_update(addr)
    
    all_passed = all(results["checks"].values())
    results["passed"] = all_passed
    
    if args.json:
        print(json.dumps(results, indent=2))
    
    if all_passed:
        print("\n✅ All checks PASSED")
        sys.exit(0)
    else:
        print("\n❌ Some checks FAILED")
        sys.exit(1)


if __name__ == "__main__":
    main()