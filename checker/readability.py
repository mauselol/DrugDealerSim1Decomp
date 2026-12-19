#!/usr/bin/env python3
"""
readability.py - Machine-code-ness metrics for Phase 2 cleanup verification.
Ensures cleanup PRs improve readability without breaking matches.

Usage:
    python checker/readability.py origin/main HEAD
    python checker/readability.py --count src/game/Foo.cpp
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path
from typing import Dict, List

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

# Same patterns as phase2.py
MACHINE_PATTERNS = [
    (r'\*\([^)]*\)\s*\(\s*(?:char|uint8_t|void)\s*\*\)\s*\w+\s*\+\s*0x', 'byte_offset'),
    (r'\(\s*(?:char|uint8_t|void)\s*\*\)\s*\w+\s*\+\s*0x', 'raw_offset'),
    (r'\bFUN_[0-9a-fA-F]+\b', 'fun_placeholder'),
    (r'\bDAT_[0-9a-fA-F]+\b', 'dat_placeholder'),
    (r'\bC_[0-9a-fA-F]+\b', 'c_placeholder'),
    (r'\bVObject\b', 'vobject_placeholder'),
    (r'\b\w+_s[0-9a-fA-F]{2,}_[0-9a-fA-F]{4,}\b', 'standin_type'),
    (r'\bt\d{4}\b', 't_var'),
    (r'\bparam_\d+\b', 'param_var'),
    (r'\biVar\d+\b', 'ivar_var'),
    (r'\buVar\d+\b', 'uvar_var'),
    (r'\blocal_[0-9a-fA-F]+\b', 'local_hex'),
    (r'\bin_(EAX|EBX|ECX|EDX|ESI|EDI|RAX|RBX|RCX|RDX|RSI|RDI|R8|R9)\b', 'in_reg'),
    (r'\(\s*(?:float|double|int|uint|bool|char|short|long|int8|int16|int32|int64|uint8|uint16|uint32|uint64|int8_t|int16_t|int32_t|int64_t|uint8_t|uint16_t|uint32_t|uint64_t)\s*\*?\s*\)', 'builtin_cast'),
    (r'extern\s+"C"\s+.*\b\w+\s*\([^)]*\)\s*[;{]', 'extern_c_cpp'),
    (r'\b(pad|padding|filler|_pad)\d*\s*\[', 'pad_array'),
]


def count_patterns(content: str) -> Dict[str, int]:
    """Count machine-code patterns in source code."""
    counts = {}
    for pattern, name in MACHINE_PATTERNS:
        counts[name] = len(re.findall(pattern, content))
    return counts


def get_changed_files(base: str, head: str) -> List[str]:
    """Get list of changed source files between base and head."""
    try:
        result = subprocess.run(
            ["git", "diff", "--name-only", base, head],
            capture_output=True, text=True, timeout=30, cwd=ROOT
        )
        if result.returncode != 0:
            return []
        files = [f for f in result.stdout.strip().split('\n') if f and (f.endswith('.cpp') or f.endswith('.h') or f.endswith('.hpp'))]
        return files
    except Exception:
        return []


def analyze_file(filepath: Path) -> Dict:
    """Analyze a single file for machine-code metrics."""
    try:
        content = filepath.read_text(encoding="utf-8", errors="ignore")
    except Exception:
        return {"file": str(filepath), "error": "read failed"}

    counts = count_patterns(content)
    total = sum(counts.values())
    lines = len(content.splitlines())
    score = total / max(1, lines) * 1000  # per 1000 lines

    return {
        "file": str(filepath.relative_to(ROOT)),
        "total_machine": total,
        "score": score,
        "lines": lines,
        "counts": counts,
    }


def main():
    ap = argparse.ArgumentParser(description="Readability metrics for Phase 2 cleanup")
    ap.add_argument("base", nargs="?", default="origin/main", help="Base commit/branch")
    ap.add_argument("head", nargs="?", default="HEAD", help="Head commit/branch")
    ap.add_argument("--count", type=Path, help="Analyze single file")
    ap.add_argument("--json", action="store_true", help="JSON output")
    ap.add_argument("--threshold", type=float, default=0.0, help="Max score increase allowed (default: 0 = no increase)")
    args = ap.parse_args()

    if args.count:
        result = analyze_file(args.count)
        if args.json:
            print(json.dumps(result, indent=2))
        else:
            print(f"File: {result['file']}")
            print(f"Score: {result['score']:.1f} (per 1000 lines)")
            print(f"Total machine patterns: {result['total_machine']}")
            print(f"Lines: {result['lines']}")
            print(f"Counts: {json.dumps(result['counts'], indent=2)}")
        return 0

    # Get changed files
    changed = get_changed_files(args.base, args.head)
    if not changed:
        print("No changed C++ files found")
        return 0

    print(f"Analyzing {len(changed)} changed files...")
    
    results = []
    total_before = 0
    total_after = 0

    for f in changed:
        filepath = ROOT / f
        if not filepath.exists():
            continue

        # Analyze current version
        after = analyze_file(filepath)
        
        # Get base version
        try:
            result = subprocess.run(
                ["git", "show", f"{args.base}:{f}"],
                capture_output=True, text=True, timeout=30, cwd=ROOT
            )
            if result.returncode == 0:
                counts_before = count_patterns(result.stdout)
                total_before_file = sum(counts_before.values())
                lines_before = len(result.stdout.splitlines())
                score_before = total_before_file / max(1, lines_before) * 1000
            else:
                score_before = 0
        except Exception:
            score_before = 0

        score_after = after["score"]
        delta = score_after - score_before

        result = {
            "file": f,
            "score_before": score_before,
            "score_after": score_after,
            "delta": delta,
            "passes": delta <= args.threshold,
        }
        results.append(result)

        status = "✓" if result["passes"] else "✗"
        print(f"  {status} {f}: {score_before:.1f} -> {score_after:.1f} (delta: {delta:+.1f})")

    # Summary
    failed = [r for r in results if not r["passes"]]
    print(f"\nSummary: {len(results)} files, {len(failed)} over threshold ({args.threshold})")

    if args.json:
        print(json.dumps({"results": results, "threshold": args.threshold}, indent=2))

    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())