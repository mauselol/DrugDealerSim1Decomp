#!/usr/bin/env python3
"""
claim.py - Function claims via GitHub Draft PRs (f4decomp-style) + local CSV fallback.

Two modes:
1. Local CSV only (--agent): claims stored in claims/claims.csv with TTL expiry
2. GitHub Draft PR (--pr): claims via `gh pr create --draft --title "CLAIM: 0xADDR"`

No tiers, no restrictions: everyone is equal. Claims expire after 2 hours.
A leaderboard (checker/leaderboard.py) shows who is contributing what models.

Usage:
    # Claim via GitHub Draft PR (recommended for multi-agent)
    python scripts/claim.py claim 0x140239520 --pr --model "nemotron-3-ultra" --harness "opencode"

    # Claim locally (single machine)
    python scripts/claim.py claim 0x140239520 --agent roster-F --ttl-min 120

    # Sync GitHub PRs -> local claims.csv
    python scripts/claim.py --sync-github

    # List claims
    python scripts/claim.py list [--all] [--json]

    # Per-function info (state, attempts, near misses, problem reports)
    python scripts/claim.py info 0x140239520 --json

    # Release claim
    python scripts/claim.py release 0x140239520 --pr
    python scripts/claim.py release 0x140239520 --agent roster-F

    # Check status
    python scripts/claim.py status [--json]
"""
import argparse
import csv
import json
import os
import re
import subprocess
import sys
import time
from datetime import datetime, timedelta, timezone
from pathlib import Path
from typing import Dict, List, Optional, Tuple

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
CLAIMS_DIR = ROOT / "claims"
CLAIMS_CSV = CLAIMS_DIR / "claims.csv"
LOCK_FILE = CLAIMS_DIR / ".lock"

FIELDS = ["addr", "agent", "claimed_at", "expires_at", "note", "model", "harness"]

DEFAULT_TTL_MIN = 120  # 2 hours


def canon(s: str) -> str:
    s = (s or "").strip().lower()
    try:
        return f"0x{int(s, 16):x}"
    except ValueError:
        raise SystemExit(f"bad address: {s!r} (expected hex like 0x14081c650)")


def now() -> datetime:
    return datetime.now(timezone.utc)


def iso(dt: datetime) -> str:
    return dt.strftime("%Y-%m-%dT%H:%M:%SZ")


def parse_dt(s: str) -> datetime:
    try:
        return datetime.strptime(s, "%Y-%m-%dT%H:%M:%SZ").replace(tzinfo=timezone.utc)
    except (TypeError, ValueError):
        return datetime(1970, 1, 1, tzinfo=timezone.utc)


def acquire_lock(timeout: int = 30):
    CLAIMS_DIR.mkdir(parents=True, exist_ok=True)
    deadline = time.time() + timeout
    while True:
        try:
            LOCK_FILE.mkdir()
            return
        except FileExistsError:
            if time.time() > deadline:
                raise SystemExit("claims lock timeout (another claim in progress?)")
            time.sleep(0.5)


def release_lock():
    try:
        LOCK_FILE.rmdir()
    except OSError:
        pass


def load_claims() -> List[Dict]:
    if not CLAIMS_CSV.exists():
        return []
    with open(CLAIMS_CSV, encoding="utf-8", newline="") as fh:
        return [r for r in csv.DictReader(fh) if r.get("addr")]


def save_claims(rows: List[Dict]):
    CLAIMS_DIR.mkdir(parents=True, exist_ok=True)
    with open(CLAIMS_CSV, "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS)
        w.writeheader()
        for r in rows:
            w.writerow({k: r.get(k, "") for k in FIELDS})


def prune_expired(rows: List[Dict]) -> List[Dict]:
    t = now()
    return [r for r in rows if parse_dt(r.get("expires_at", "")) > t]


def count_failures() -> int:
    """Count failed verification PRs from tracker/failures.csv."""
    failures_csv = ROOT / "tracker" / "failures.csv"
    if not failures_csv.exists():
        return 0
    try:
        with open(failures_csv, encoding="utf-8") as f:
            reader = csv.DictReader(f)
            # Count unique addresses with failures
            failed_addrs = set()
            for row in reader:
                addr = row.get("address", "").strip()
                if addr:
                    failed_addrs.add(addr.lower())
            return len(failed_addrs)
    except Exception:
        return 0


def get_tier_limits(tier: str) -> Dict:
    return TIERS.get(tier, TIERS["New"])


def check_tier_limits(tier: str, current_claims: int, daily_submissions: int) -> Tuple[bool, str]:
    """Check if agent can claim more. Returns (allowed, reason)."""
    limits = get_tier_limits(tier)
    if current_claims >= limits["max_concurrent"]:
        return False, f"max concurrent claims ({limits['max_concurrent']}) reached for {tier}"
    if daily_submissions >= limits["max_daily"]:
        return False, f"daily submission limit ({limits['max_daily']}) reached for {tier}"
    return True, ""


# --- GitHub PR Claim Integration ---

def gh_pr_list_claims() -> List[Dict]:
    """List open draft PRs with title starting with 'CLAIM: '."""
    try:
        cmd = [
            "gh", "pr", "list", "--state", "open", "--json",
            "number,title,body,author,updatedAt,headRefName",
            "--limit", "200"
        ]
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
        if result.returncode != 0:
            return []
        prs = json.loads(result.stdout)
        claims = []
        for pr in prs:
            title = pr.get("title", "")
            if title.startswith("CLAIM: "):
                addr = title[7:].strip()  # Remove "CLAIM: "
                # Parse body for metadata
                body = pr.get("body", "")
                model = ""
                harness = ""
                for line in body.split("\n"):
                    if line.startswith("model: "):
                        model = line[7:].strip()
                    elif line.startswith("harness: "):
                        harness = line[9:].strip()
                claims.append({
                    "pr_number": pr["number"],
                    "addr": canon(addr),
                    "agent": pr["author"]["login"],
                    "model": model,
                    "harness": harness,
                    "claimed_at": pr["updatedAt"],
                    "expires_at": "",  # No TTL for PR claims - staleness handled by Action
                    "note": "",
                    "source": "github_pr"
                })
        return claims
    except Exception as e:
        print(f"Warning: failed to list GitHub claims: {e}", file=sys.stderr)
        return []


def create_claim_pr(addr: str, model: str, harness: str) -> Tuple[bool, str]:
    """Create a draft PR to claim a function."""
    try:
        title = f"CLAIM: {addr}"
        body = f"claim: {addr}\nmodel: {model}\nharness: {harness}"
        cmd = ["gh", "pr", "create", "--draft", "--title", title, "--body", body]
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
        if result.returncode == 0:
            # Extract PR URL/number from output
            url = result.stdout.strip()
            return True, url
        else:
            return False, result.stderr
    except Exception as e:
        return False, str(e)


def close_claim_pr(pr_number: str, delete_branch: bool = True) -> Tuple[bool, str]:
    """Close (release) a claim PR."""
    try:
        cmd = ["gh", "pr", "close", pr_number]
        if delete_branch:
            cmd.append("--delete-branch")
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
        return result.returncode == 0, result.stderr
    except Exception as e:
        return False, str(e)


def ready_claim_pr(pr_number: str) -> Tuple[bool, str]:
    """Mark claim PR as ready for review."""
    try:
        cmd = ["gh", "pr", "ready", pr_number]
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
        return result.returncode == 0, result.stderr
    except Exception as e:
        return False, str(e)


def sync_github_to_local():
    """Read open claim PRs and update local claims.csv."""
    github_claims = gh_pr_list_claims()
    local_claims = load_claims()
    local_by_addr = {r["addr"]: r for r in local_claims}

    # Merge: GitHub PRs are authoritative
    for gc in github_claims:
        addr = gc["addr"]
        # Update or add
        local_by_addr[addr] = gc

    # Keep local-only claims that aren't expired
    pruned = prune_expired(list(local_by_addr.values()))
    save_claims(pruned)
    return github_claims


# --- Main Commands ---

def cmd_claim(args):
    addr = canon(args.addr)
    model = args.model or "unknown"
    harness = args.harness or "unknown"

    if args.pr:
        # GitHub Draft PR claim - no tiers, no restrictions
        success, msg = create_claim_pr(addr, model, harness)
        if not success:
            print(f"FAILED to create claim PR: {msg}", file=sys.stderr)
            return 1
        print(f"Created claim PR: {msg}")
        return 0
    else:
        # Local CSV claim
        if not args.agent:
            print("--agent required for local claims", file=sys.stderr)
            return 3

        acquire_lock()
        try:
            rows = prune_expired(load_claims())
            by = {r["addr"]: r for r in rows}

            if addr in by and by[addr]["agent"].lower() != args.agent.lower():
                existing = by[addr]
                print(f"REFUSED {addr}: already claimed by {existing['agent']} until {existing['expires_at']}", file=sys.stderr)
                return 2

            exp = iso(now() + timedelta(minutes=args.ttl_min))
            rows = [r for r in rows if r["addr"] != addr]
            rows.append({
                "addr": addr,
                "agent": args.agent,
                "claimed_at": iso(now()),
                "expires_at": exp,
                "note": args.note or "",
                "model": model,
                "harness": harness,
            })
            save_claims(rows)
            print(f"claimed {addr} for {args.agent} until {exp}")
            return 0
        finally:
            release_lock()


def cmd_release(args):
    addr = canon(args.addr)

    if args.pr:
        # Find PR by title
        github_claims = gh_pr_list_claims()
        my_user = get_gh_user()
        my_claim = next((c for c in github_claims if c["addr"] == addr and c["agent"] == my_user), None)
        if not my_claim:
            print(f"No claim PR found for {addr} by {my_user}", file=sys.stderr)
            return 1
        success, msg = close_claim_pr(str(my_claim["pr_number"]), delete_branch=not args.keep_branch)
        if success:
            print(f"Released claim PR for {addr}")
            return 0
        else:
            print(f"FAILED to close PR: {msg}", file=sys.stderr)
            return 1
    else:
        # Local CSV release
        if not args.agent:
            print("--agent required for local release", file=sys.stderr)
            return 3
        acquire_lock()
        try:
            rows = prune_expired(load_claims())
            keep, dropped = [], []
            for r in rows:
                if r["addr"] == addr and (args.force or r["agent"].lower() == args.agent.lower()):
                    dropped.append(r["addr"])
                else:
                    keep.append(r)
            save_claims(keep)
            print(f"released: {', '.join(dropped) if dropped else 'nothing'}")
            return 0
        finally:
            release_lock()


def cmd_list(args):
    # Sync from GitHub first if requested
    if args.sync_github:
        sync_github_to_local()

    rows = load_claims() if args.all else prune_expired(load_claims())

    if args.json:
        print(json.dumps({"claims": rows}, indent=2))
    else:
        for r in rows:
            src = r.get("source", "local")
            model = r.get("model", "")
            harness = r.get("harness", "")
            tier = r.get("tier", "")
            extra = f" [{src}]" + (f" model={model}" if model else "") + (f" harness={harness}" if harness else "") + (f" tier={tier}" if tier else "")
            print(f"{r['addr']:<14} {r['agent']:<14} expires {r.get('expires_at', 'N/A'):<20} {r.get('note','')}{extra}")


def cmd_status(args):
    """Show status: verified count, failures, current claims. No tiers."""
    # Use tracker for verified count (byte_match=yes + verified_semantic)
    tracker_csv = ROOT / "tracker" / "functions.csv"
    verified = 0
    if tracker_csv.exists():
        with open(tracker_csv, encoding="utf-8") as f:
            reader = csv.DictReader(f)
            for row in reader:
                status = row.get("status", "")
                if status in ("verified", "verified_semantic"):
                    verified += 1

    fail_count = count_failures()

    github_claims = gh_pr_list_claims()
    my_user = get_gh_user()
    my_claims = [c for c in github_claims if c["agent"] == my_user]

    result = {
        "verified_functions": verified,
        "fail_count": fail_count,
        "current_claims": len(my_claims),
        "claim_ttl_minutes": DEFAULT_TTL_MIN,
        "leaderboard": "python checker/leaderboard.py",
    }

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        print(f"Verified functions: {verified}")
        print(f"Failures: {fail_count}")
        print(f"Current claims: {len(my_claims)}")
        print(f"Claim TTL: {DEFAULT_TTL_MIN} minutes (2 hours)")
        print("Leaderboard: python checker/leaderboard.py")


def cmd_sync_github(args):
    """Sync GitHub claim PRs to local claims.csv."""
    claims = sync_github_to_local()
    print(f"Synced {len(claims)} claim PRs from GitHub")
    for c in claims:
        print(f"  {c['addr']} - {c['agent']} (PR #{c['pr_number']})")


def cmd_info(args):
    """Per-function info (mirrors f4decomp function_info): state, attempts, near misses, problem reports."""
    addr = canon(args.addr)

    info = {
        "address": addr,
        "size": None,
        "band": None,
        "state": "unknown",
        "source_file": None,
        "symbol": None,
        "class": None,
        "status": None,
        "earlier_claims": 0,
        "give_ups": 0,
        "failed_verifications": 0,
        "near_misses": 0,
        "checkpoints": 0,
        "open_problem_reports": 0,
    }

    # Tracker row
    tracker_csv = ROOT / "tracker" / "functions.csv"
    if tracker_csv.exists():
        with open(tracker_csv, encoding="utf-8") as f:
            for row in csv.DictReader(f):
                if row.get("address", "").lower() == addr:
                    size = int(row.get("size") or 0)
                    info.update({
                        "size": size,
                        "band": ("<=255" if size <= 255 else "256-511" if size <= 511
                                 else "512-1K" if size <= 1024 else "1K-4K" if size <= 4096 else "4K+"),
                        "source_file": row.get("unit"),
                        "symbol": row.get("name"),
                        "class": row.get("class"),
                        "status": row.get("status"),
                        "attempts": int(row.get("attempts") or 0),
                        "state": {"verified": "matched", "verified_semantic": "matched_semantic"}.get(
                            row.get("status", ""), "open"),
                    })
                    break

    # Failures (give-ups / problem reports)
    failures_csv = ROOT / "tracker" / "failures.csv"
    if failures_csv.exists():
        with open(failures_csv, encoding="utf-8") as f:
            for row in csv.DictReader(f):
                if row.get("address", "").lower() == addr:
                    info["give_ups"] += 1
                    info["open_problem_reports"] += 1

    # Best attempts (near misses / checkpoints)
    ba = ROOT / "packs" / "main" / addr / "best_attempts.json"
    if ba.exists():
        try:
            attempts = json.loads(ba.read_text(encoding="utf-8"))
        except (json.JSONDecodeError, OSError):
            attempts = []
        info["checkpoints"] = len(attempts)
        if attempts:
            best = min(a.get("diff_bytes", 999) for a in attempts)
            info["best_diff_bytes"] = best
            info["near_misses"] = sum(1 for a in attempts if a.get("diff_bytes", 999) > 0)

    info["earlier_claims"] = info.get("attempts", 0)

    if args.json:
        print(json.dumps(info, indent=2))
    else:
        print(f"{info['address']}  {info['symbol']}  size={info['size']} band={info['band']}")
        print(f"  state: {info['state']}  class: {info['class']}  source: {info['source_file']}")
        print(f"  earlier claims: {info['earlier_claims']}  give-ups: {info['give_ups']}  "
              f"near misses: {info['near_misses']}  checkpoints: {info['checkpoints']}  "
              f"problem reports: {info['open_problem_reports']}")
        if "best_diff_bytes" in info:
            print(f"  best diff: {info['best_diff_bytes']} bytes")
    return 0



def get_gh_user() -> str:
    """Get current GitHub username."""
    try:
        result = subprocess.run(["gh", "api", "user", "--jq", ".login"], capture_output=True, text=True, timeout=10)
        if result.returncode == 0:
            return result.stdout.strip()
    except Exception:
        pass
    return "unknown"


def main():
    ap = argparse.ArgumentParser(description="Function claims via GitHub Draft PRs + local CSV")
    sub = ap.add_subparsers(dest="cmd", required=True)

    # claim
    p_claim = sub.add_parser("claim", help="Claim a function")
    p_claim.add_argument("addr", help="Function address (e.g., 0x140239520)")
    p_claim.add_argument("--pr", action="store_true", help="Claim via GitHub Draft PR (recommended)")
    p_claim.add_argument("--agent", help="Agent name (required for local claims)")
    p_claim.add_argument("--model", help="Model name (e.g., nemotron-3-ultra)")
    p_claim.add_argument("--harness", help="Harness name (e.g., opencode)")
    p_claim.add_argument("--ttl-min", type=int, default=DEFAULT_TTL_MIN, help="TTL in minutes (local only)")
    p_claim.add_argument("--note", default="", help="Note for local claim")

    # release
    p_release = sub.add_parser("release", help="Release a claim")
    p_release.add_argument("addr", help="Function address")
    p_release.add_argument("--pr", action="store_true", help="Release via GitHub PR")
    p_release.add_argument("--agent", help="Agent name (local only)")
    p_release.add_argument("--force", action="store_true", help="Force release any agent's claim (local only)")
    p_release.add_argument("--keep-branch", action="store_true", help="Don't delete branch when closing PR")

    # list
    p_list = sub.add_parser("list", help="List claims")
    p_list.add_argument("--all", action="store_true", help="Show expired claims too")
    p_list.add_argument("--json", action="store_true", help="JSON output")
    p_list.add_argument("--sync-github", action="store_true", help="Sync from GitHub first")

    # status
    p_status = sub.add_parser("status", help="Show status: verified count, failures, claims")
    p_status.add_argument("--json", action="store_true", help="JSON output")

    # sync-github
    p_sync = sub.add_parser("sync-github", help="Sync GitHub claim PRs to local CSV")

    # ready (mark PR ready for review)
    p_ready = sub.add_parser("ready", help="Mark claim PR as ready for review")
    p_ready.add_argument("addr", help="Function address")

    # info (per-function info, mirrors f4decomp function_info)
    p_info = sub.add_parser("info", help="Per-function info: state, attempts, near misses, problem reports")
    p_info.add_argument("addr", help="Function address (e.g., 0x140239520)")
    p_info.add_argument("--json", action="store_true", help="JSON output")

    args = ap.parse_args()

    if args.cmd == "claim":
        return cmd_claim(args)
    elif args.cmd == "release":
        return cmd_release(args)
    elif args.cmd == "list":
        return cmd_list(args)
    elif args.cmd == "status":
        return cmd_status(args)
    elif args.cmd == "sync-github":
        return cmd_sync_github(args)
    elif args.cmd == "ready":
        # Find PR and mark ready
        addr = canon(args.addr)
        github_claims = gh_pr_list_claims()
        my_user = get_gh_user()
        my_claim = next((c for c in github_claims if c["addr"] == addr and c["agent"] == my_user), None)
        if not my_claim:
            print(f"No claim PR found for {addr} by {my_user}", file=sys.stderr)
            return 1
        success, msg = ready_claim_pr(str(my_claim["pr_number"]))
        if success:
            print(f"Marked PR #{my_claim['pr_number']} as ready for review")
            return 0
        else:
            print(f"FAILED: {msg}", file=sys.stderr)
            return 1
    elif args.cmd == "info":
        return cmd_info(args)
    else:
        ap.print_help()
        return 1


if __name__ == "__main__":
    sys.exit(main())