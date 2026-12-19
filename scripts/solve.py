#!/usr/bin/env python3
"""
solve.py - Heuristic auto-fix loop for DDS1 decompilation (not a solver:
it claims, checks, applies pattern fixes and records - expect to iterate by hand).
Combines: claim -> load pack -> iterate (edit -> check.py -> fix) -> record -> submit.

Usage:
    python scripts/solve.py 0x140239520 --auto --max-attempts 5 --json
    python scripts/solve.py 0x140239520 --interactive  # step through manually
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path
from typing import Dict, List, Optional, Tuple

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
CHECK_PY = HERE / "check.py"
TASK_PY = HERE / "task.py"
CLAIM_PY = HERE / "claim.py"

# Fix strategies mapped from check.py quick-check reasons
FIX_STRATEGIES = {
    "possible_return_value_mismatch": [
        "fix_return_logic",
    ],
    "regalloc": [
        "reorder_locals",
        "add_restrict",
    ],
    "schedule": [
        "reorder_statements",
    ],
    "frame": [
        "adjust_stack_allocation",
    ],
    "relocations": [
        "use_correct_callee_names",
    ],
    "byte_mismatch_at": [
        "fix_first_mismatch",
    ],
}

# Common fix patterns (referenced from library/codegen.md)
FIX_PATTERNS = {
    "fix_return_logic": [
        # Pattern: return false -> return actual comparison
        (r"return false;", "return Owner->Handle == Handle;"),
        (r"return 0;", "return Owner->Handle == Handle;"),
        (r"return true;", "return Owner->Handle == Handle;"),
    ],
    "reorder_locals": [
        # Swap declaration order of two locals
    ],
    "add_restrict": [
        # Add __restrict to pointer parameters
    ],
    "reorder_statements": [
        # Reorder independent statements
    ],
    "adjust_stack_allocation": [
        # Add/remove local variables to change frame
    ],
    "use_correct_callee_names": [
        # Use FUN_<addr> or real names for callees
    ],
    "fix_first_mismatch": [
        # Generic: look at diff and fix
    ],
}


def load_pack(pack_dir: Path) -> Dict:
    """Load pack.json metadata."""
    f = pack_dir / "pack.json"
    if not f.exists():
        raise FileNotFoundError(f"pack.json not found in {pack_dir}")
    return json.loads(f.read_text(encoding="utf-8"))


def load_source(source_path: Path) -> str:
    return source_path.read_text(encoding="utf-8")


def save_source(source_path: Path, content: str):
    source_path.write_text(content, encoding="utf-8")


def run_check(source_path: Path, pack_dir: Path, quick_check: bool = False) -> Dict:
    """Run check.py and return parsed JSON result."""
    cmd = [sys.executable, str(CHECK_PY), str(source_path), "--pack", str(pack_dir), "--json"]
    if quick_check:
        cmd.append("--quick-check")
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=ROOT)
    try:
        return json.loads(result.stdout.strip())
    except json.JSONDecodeError:
        return {
            "status": "ERROR",
            "reason": f"check.py output not JSON: {result.stdout[:200]}",
            "diff_bytes": 0,
            "raw_output": result.stdout,
            "stderr": result.stderr,
        }


def claim_function(addr: str, model: str, harness: str, use_pr: bool) -> Tuple[bool, str, Optional[str]]:
    """Claim function via claim.py. Returns (success, message, pr_url)."""
    cmd = [sys.executable, str(CLAIM_PY), "claim", addr, "--model", model, "--harness", harness]
    if use_pr:
        cmd.append("--pr")
    else:
        # Local claim needs agent name
        cmd.extend(["--agent", harness])  # use harness as agent name for local
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
    if result.returncode == 0:
        pr_url = None
        if use_pr:
            # Extract PR URL from output
            for line in result.stdout.split("\n"):
                if line.startswith("Created claim PR:") or "github.com" in line:
                    pr_url = line.split("Created claim PR:")[-1].strip()
                    break
        return True, result.stdout.strip(), pr_url
    else:
        return False, result.stderr.strip(), None


def release_claim(addr: str, harness: str, use_pr: bool) -> bool:
    """Release claim."""
    cmd = [sys.executable, str(CLAIM_PY), "release", addr]
    if use_pr:
        cmd.append("--pr")
    else:
        cmd.extend(["--agent", harness])
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
    return result.returncode == 0


def ready_claim(addr: str, harness: str, use_pr: bool) -> bool:
    """Mark PR ready for review."""
    if not use_pr:
        return True  # Local claims don't need "ready"
    cmd = [sys.executable, str(CLAIM_PY), "ready", addr]
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
    return result.returncode == 0


def classify_failure(result: Dict) -> str:
    """Classify failure reason into category."""
    reason = result.get("reason", "").lower()
    if "compile" in reason:
        return "compile_error"
    if "lint" in reason:
        return "lint_refused"
    if "return_value" in reason:
        return "logic_mismatch"
    if "regalloc" in reason:
        return "regalloc"
    if "schedule" in reason:
        return "schedule"
    if "frame" in reason:
        return "frame"
    if "relocation" in reason:
        return "relocation"
    return "unknown"


def record_result(addr: str, pack_dir: Path, status: str, source: str, result: Dict, 
                  model: str = "unknown", harness: str = "unknown", pr_url: str = None):
    """Append row to results.csv in the subagent workspace and update best_attempts.json."""
    pack = load_pack(pack_dir)
    row = {
        "addr": addr,
        "size": pack["size"],
        "name": pack.get("signature", "").split("(")[0].strip().split()[-1] if pack.get("signature") else "FUN_" + addr[2:],
        "class": "unknown",
        "status": status,
        "byte_match": "yes" if status == "verified" and result.get("diff_bytes", 1) == 0 else "no",
        "solver": "auto",
        "model": model,
        "harness": harness,
        "orig_hex": "",  # Would need to load original.bin
        "cand_hex": "",
        "first_diff": "",
        "cause": classify_failure(result) if status == "failed" else "",
        "notes": result.get("reason", "") + (f" PR: {pr_url}" if pr_url else ""),
    }
    print(f"RESULT ROW: {json.dumps(row)}")

    # Persist the row so the merge gate can pick it up (results.csv in repo root)
    results_csv = ROOT / "results.csv"
    try:
        import csv as _csv
        write_header = not results_csv.exists()
        with open(results_csv, "a", newline="", encoding="utf-8") as fh:
            w = _csv.DictWriter(fh, fieldnames=list(row.keys()))
            if write_header:
                w.writeheader()
            w.writerow(row)
        print(f"  Appended row to {results_csv.name} (merge via checker/merge_results.py)")
    except OSError as e:
        print(f"  [WARN] could not append to results.csv: {e}")

    # Update best_attempts.json
    best_attempts_file = pack_dir / "best_attempts.json"
    attempts = []
    if best_attempts_file.exists():
        try:
            attempts = json.loads(best_attempts_file.read_text())
        except:
            attempts = []
    
    new_attempt = {
        "code": source,
        "diff_bytes": result.get("diff_bytes", 999),
        "note": f"attempt {len(attempts)+1}: {status} - {result.get('reason', '')}",
        "status": status,
        "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())
    }
    attempts.append(new_attempt)
    # Sort by diff_bytes ascending, keep top 10
    attempts.sort(key=lambda x: x["diff_bytes"])
    attempts = attempts[:10]
    
    best_attempts_file.write_text(json.dumps(attempts, indent=2), encoding="utf-8")
    print(f"  Updated best_attempts.json (top={attempts[0]['diff_bytes'] if attempts else 'N/A'} bytes)")
    
    return row


def apply_fix(source: str, reason: str, pack: Dict, attempt: int) -> str:
    """Apply heuristic fix based on failure reason. Returns modified source."""
    lines = source.splitlines()
    reason_lower = reason.lower()

    # Fix 1: return false/0 -> proper comparison
    if "return_value" in reason_lower or "mismatch" in reason_lower:
        for i, line in enumerate(lines):
            stripped = line.strip()
            if stripped in ("return false;", "return 0;", "return 0") and "// TODO" not in line:
                # Find the function signature to understand params
                func_params = ""
                for j in range(i-1, -1, -1):
                    if "(" in lines[j] and ")" in lines[j]:
                        func_params = lines[j]
                        break
                # Heuristic: if function takes Owner and Handle, compare them
                if "Owner" in func_params and "Handle" in func_params:
                    indent = len(line) - len(line.lstrip())
                    lines[i] = " " * indent + "return Owner->Handle == Handle;"
                    print(f"  Applied fix: return comparison at line {i+1}")
                    break
                elif "this" in func_params.lower() or "ptr" in func_params.lower():
                    indent = len(line) - len(line.lstrip())
                    lines[i] = " " * indent + "return *reinterpret_cast<const long long*>((char*)this + 8) == Handle;"
                    print(f"  Applied fix: byte offset comparison at line {i+1}")
                    break
                # Generic: try to return the first comparison-like expression in function
                elif attempt >= 2:
                    # Look for any comparison in the function
                    for k in range(i-1, -1, -1):
                        if "==" in lines[k] or "!=" in lines[k]:
                            cmp = lines[k].strip()
                            if cmp.endswith(";") or cmp.endswith(")"):
                                # Extract the comparison expression
                                if "==" in cmp:
                                    expr = cmp.split("==")[1].split(";")[0].strip()
                                else:
                                    expr = cmp.split("!=")[1].split(";")[0].strip()
                                indent = len(line) - len(line.lstrip())
                                lines[i] = " " * indent + f"return {expr};"
                                print(f"  Applied fix: extracted comparison '{expr}' at line {i+1}")
                                break

    # Fix 2: Add __restrict to pointer parameters (regalloc)
    if "regalloc" in reason_lower:
        for i, line in enumerate(lines):
            if "(" in line and ")" in line and "*" in line and "__restrict" not in line:
                # Add __restrict to first pointer param
                new_line = re.sub(r"(\w+\s*\*)", r"__restrict \1", line, count=1)
                if new_line != line:
                    lines[i] = new_line
                    print(f"  Applied fix: __restrict at line {i+1}")
                    break

    # Fix 3: Reorder local declarations (schedule/frame)
    if "schedule" in reason_lower or "frame" in reason_lower:
        # Find local variable declarations in function body
        in_func = False
        brace_count = 0
        decl_lines = []
        for i, line in enumerate(lines):
            if "{" in line and not in_func:
                in_func = True
            if in_func:
                brace_count += line.count("{")
                brace_count -= line.count("}")
                # Look for local variable declarations
                if re.match(r"^\s+(int|long|short|char|bool|float|double|auto|void\*|long long)\s+\w+\s*[=;]", line.strip()):
                    decl_lines.append((i, line))
                if brace_count <= 0 and in_func:
                    break
        # Swap first two declarations if there are at least 2
        if len(decl_lines) >= 2:
            i1, l1 = decl_lines[0]
            i2, l2 = decl_lines[1]
            lines[i1], lines[i2] = l2, l1
            print(f"  Applied fix: swapped local declarations at lines {i1+1} and {i2+1}")

    # Fix 4 (frame): no automatic source change.
    # Q1 forbids codegen steering (volatile locals, pragmas, barriers), so the
    # loop only reports frame mismatches for a human/agent to fix by reshaping
    # the real code (different but equivalent C++ expressions).

    # Fix 5: Try different callee names (relocations)
    if "relocation" in reason_lower:
        # Replace FUN_<addr> with more specific names if we know them
        for i, line in enumerate(lines):
            if "FUN_" in line:
                # Could replace with known names from pack.json callees
                pass

    # Fix 6: Fix first byte mismatch
    if "byte_mismatch" in reason_lower or "diff" in reason_lower:
        if attempt >= 2:
            # Try adding/removing redundant parentheses or casts
            for i, line in enumerate(lines):
                if "return" in line and "(" in line and ")" in line:
                    # Try removing extra parens
                    new_line = line.replace("(((", "(").replace(")))", ")")
                    if new_line != line:
                        lines[i] = new_line
                        print(f"  Applied fix: simplified parens at line {i+1}")
                        break

    return "\n".join(lines)


def solve_auto(addr: str, max_attempts: int = 5, use_pr: bool = False, model: str = "unknown", harness: str = "opencode", force: bool = False) -> Dict:
    """Autonomous solve loop."""
    addr_canon = addr.lower().replace("0x", "")
    full_addr = f"0x{addr_canon}"

    print(f"=== Solving {full_addr} ===")

    # 0. Refuse already-verified functions (tracker is the shared record across machines)
    tracker_csv = ROOT / "tracker" / "functions.csv"
    if tracker_csv.exists() and not force:
        import csv as _csv
        with open(tracker_csv, encoding="utf-8") as f:
            for row in _csv.DictReader(f):
                if row.get("address", "").lower() == full_addr and row.get("status", "") in ("verified", "verified_semantic"):
                    print(f"   [SKIP] {full_addr} is already {row['status']} in the tracker (pull first; --force to redo)")
                    return {"result": "ALREADY_VERIFIED", "address": full_addr, "status": row["status"]}

    # 1. Claim
    print("1. Claiming function...")
    success, msg, pr_url = claim_function(full_addr, model, harness, use_pr)
    if not success:
        return {"result": "CLAIM_FAILED", "message": msg, "address": full_addr}
    print(f"   {msg}")

    # 2. Find pack (generate it on demand if missing)
    pack_dir = ROOT / "packs" / "main" / full_addr
    if not pack_dir.exists():
        print(f"   No pack for {full_addr} - generating...")
        gen = subprocess.run(
            [sys.executable, str(HERE / "generate_packs.py"), "--addrs", full_addr],
            capture_output=True, text=True, timeout=600, cwd=ROOT)
        if gen.returncode != 0 or not pack_dir.exists():
            release_claim(full_addr, harness, use_pr)
            detail = (gen.stdout or gen.stderr or "").strip().splitlines()
            detail = detail[-2] if len(detail) >= 2 else (detail[0] if detail else "no output")
            return {"result": "NO_PACK", "message": f"Pack generation failed for {full_addr}: {detail}", "address": full_addr}
        print("   Pack generated.")

    pack = load_pack(pack_dir)
    source_path = pack_dir / "starter.cpp"

    # Load best prior attempt
    best_attempts_file = pack_dir / "best_attempts.json"
    if best_attempts_file.exists():
        attempts = json.loads(best_attempts_file.read_text())
        if attempts:
            best = attempts[0]
            if best.get("diff_bytes", 999) > 0:  # Don't use already-perfect attempts
                save_source(source_path, best["code"])
                print(f"   Loaded best prior attempt (diff={best['diff_bytes']})")

    # 3. Solve loop
    for attempt in range(max_attempts):
        print(f"\n--- Attempt {attempt + 1}/{max_attempts} ---")

        # Read current source
        source = load_source(source_path)
        print(f"   Source size: {len(source)} chars")

        # Run check
        print("   Running check.py...")
        result = run_check(source_path, pack_dir, quick_check=(attempt > 0))

        status = result.get("status", "ERROR")
        reason = result.get("reason", "")
        diff_bytes = result.get("diff_bytes", 0)

        print(f"   Result: {status} - {reason} ({diff_bytes} bytes)")

        if status == "MATCH":
            print("   [OK] MATCH!")
            record_result(full_addr, pack_dir, "verified", source, result, model, harness, pr_url)
            if use_pr:
                ready_claim(full_addr, harness, use_pr)
            return {
                "result": "MATCH",
                "address": full_addr,
                "attempts": attempt + 1,
                "pr_url": pr_url,
                "diff_bytes": 0,
            }

        if status == "EQUIVALENT":
            # Heuristic equivalence is NOT proof - run the real oracle differential first
            print("   [EQUIV] Quick-check suggests equivalence - running prove.py...")
            proof = subprocess.run(
                [sys.executable, str(HERE / "prove.py"), full_addr, "--pack", str(pack_dir), "--json"],
                capture_output=True, text=True, timeout=600, cwd=ROOT)
            if proof.returncode == 0:
                print("   [OK] prove.py confirmed semantic equivalence")
                record_result(full_addr, pack_dir, "verified_semantic", source, result, model, harness, pr_url)
                if use_pr:
                    ready_claim(full_addr, harness, use_pr)
                return {
                    "result": "SEMANTIC_VERIFIED",
                    "address": full_addr,
                    "attempts": attempt + 1,
                    "pr_url": pr_url,
                    "diff_bytes": diff_bytes,
                }
            print(f"   [FIX] prove.py rejected equivalence - treating as DIFFERS")
            source = apply_fix(source, reason, pack, attempt)
            save_source(source_path, source)
            continue

        if status in ("COMPILE_ERROR", "LINT_REFUSED"):
            print(f"   [ERR] {status}: {result.get('errors', reason)}")
            # Try to fix compile/lint errors
            source = apply_fix(source, reason, pack, attempt)
            save_source(source_path, source)
            continue

        if status == "DIFFERS":
            print(f"   [FIX] Applying fix for: {reason}")
            source = apply_fix(source, reason, pack, attempt)
            save_source(source_path, source)
            continue

        # Unknown status
        print(f"   [ERR] Unknown status: {status}")
        break

    # Max attempts reached - give up
    print(f"\n[ERR] Max attempts ({max_attempts}) reached")
    final_source = load_source(source_path)
    record_result(full_addr, pack_dir, "failed", final_source, result, model, harness)
    release_claim(full_addr, harness, use_pr)

    return {
        "result": "FAILED",
        "address": full_addr,
        "attempts": max_attempts,
        "last_status": status,
        "last_reason": reason,
        "diff_bytes": diff_bytes,
        "best_code": final_source,
    }


def solve_interactive(addr: str, model: str = "auto", harness: str = "opencode") -> Dict:
    """Interactive solve mode - step through manually."""
    print("Interactive mode not fully implemented yet.")
    return {"result": "NOT_IMPLEMENTED"}


def main():
    ap = argparse.ArgumentParser(description="Autonomous function solving loop")
    ap.add_argument("address", help="Function address (e.g., 0x140239520)")
    ap.add_argument("--auto", action="store_true", help="Auto-fix loop (heuristic)")
    ap.add_argument("--interactive", action="store_true", help="Interactive mode")
    ap.add_argument("--max-attempts", type=int, default=5, help="Max fix attempts")
    ap.add_argument("--pr", action="store_true", help="Use GitHub Draft PR for claims")
    ap.add_argument("--model", default="unknown", help="Model name for claim/leaderboard (e.g. 'SubQ Savant 1.4')")
    ap.add_argument("--harness", default="opencode", help="Harness name for claim")
    ap.add_argument("--force", action="store_true", help="Re-solve even if already verified in the tracker")
    ap.add_argument("--json", action="store_true", help="JSON output")
    args = ap.parse_args()

    if args.auto:
        result = solve_auto(args.address, args.max_attempts, args.pr, args.model, args.harness, args.force)
    elif args.interactive:
        result = solve_interactive(args.address, args.model, args.harness)
    else:
        print("Must specify --auto or --interactive")
        return 1

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        print(f"\n=== RESULT: {result.get('result', 'UNKNOWN')} ===")
        for k, v in result.items():
            if k != "result":
                print(f"  {k}: {v}")

    # Exit code based on result
    exit_codes = {
        "MATCH": 0,
        "SEMANTIC_VERIFIED": 0,
        "ALREADY_VERIFIED": 0,
        "FAILED": 1,
        "CLAIM_FAILED": 2,
        "NO_PACK": 3,
        "NOT_IMPLEMENTED": 4,
    }
    return exit_codes.get(result.get("result", "UNKNOWN"), 1)


if __name__ == "__main__":
    sys.exit(main())