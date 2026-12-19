#!/usr/bin/env python3
"""
phase2.py - Phase 2 cleanup tooling for DDS1 decompilation.
Ranks files/functions by "machine-code-ness" metrics.

Usage:
    python scripts/phase2.py --list --json
    python scripts/phase2.py src/game/Foo.cpp --json
"""
import argparse
import json
import re
import sys
from pathlib import Path
from typing import Dict, List

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SRC_DIRS = [
    ROOT / "src" / "game",
    ROOT / "src" / "reconstructed",
    ROOT / "match" / "slices",
]

# Patterns that indicate "machine code" style (lower is better)
MACHINE_PATTERNS = [
    # Byte offsets
    (r'\*\([^)]*\)\s*\(\s*(?:char|uint8_t|void)\s*\*\)\s*\w+\s*\+\s*0x', 'byte_offset'),
    (r'\(\s*(?:char|uint8_t|void)\s*\*\)\s*\w+\s*\+\s*0x', 'raw_offset'),
    # Placeholder names
    (r'\bFUN_[0-9a-fA-F]+\b', 'fun_placeholder'),
    (r'\bDAT_[0-9a-fA-F]+\b', 'dat_placeholder'),
    (r'\bC_[0-9a-fA-F]+\b', 'c_placeholder'),
    (r'\bVObject\b', 'vobject_placeholder'),
    (r'\b\w+_s[0-9a-fA-F]{2,}_[0-9a-fA-F]{4,}\b', 'standin_type'),
    # Machine variable names
    (r'\bt\d{4}\b', 't_var'),
    (r'\bparam_\d+\b', 'param_var'),
    (r'\biVar\d+\b', 'ivar_var'),
    (r'\buVar\d+\b', 'uvar_var'),
    (r'\blocal_[0-9a-fA-F]+\b', 'local_hex'),
    (r'\bin_(EAX|EBX|ECX|EDX|ESI|EDI|RAX|RBX|RCX|RDX|RSI|RDI|R8|R9)\b', 'in_reg'),
    # Casts to built-in/pointer types
    (r'\(\s*(?:float|double|int|uint|bool|char|short|long|int8|int16|int32|int64|uint8|uint16|uint32|uint64|int8_t|int16_t|int32_t|int64_t|uint8_t|uint16_t|uint32_t|uint64_t)\s*\*?\s*\)', 'builtin_cast'),
    # extern "C" on C++ functions
    (r'extern\s+"C"\s+.*\b\w+\s*\([^)]*\)\s*[;{]', 'extern_c_cpp'),
    # pad/filler arrays
    (r'\b(pad|padding|filler|_pad)\d*\s*\[', 'pad_array'),
]


def scan_file(filepath: Path) -> Dict:
    """Scan a single .cpp/.h file for machine-code patterns."""
    filepath = filepath.resolve()
    try:
        content = filepath.read_text(encoding="utf-8", errors="ignore")
    except Exception:
        return {"file": str(filepath), "error": "read failed"}

    lines = content.splitlines()
    try:
        rel = str(filepath.relative_to(ROOT.resolve()))
    except ValueError:
        rel = str(filepath)
    results = {
        "file": rel,
        "total_lines": len(lines),
        "counts": {},
        "functions": [],
    }

    for pattern, name in MACHINE_PATTERNS:
        matches = list(re.finditer(pattern, content))
        results["counts"][name] = len(matches)

    # Find function definitions (simplified)
    func_pattern = re.compile(r'^(?:\w+\s+)*\w+\s+\w+\s*\([^)]*\)\s*\{', re.MULTILINE)
    for match in func_pattern.finditer(content):
        # Get function name
        line_start = content.rfind('\n', 0, match.start()) + 1
        line = content[line_start:match.end()].split('\n')[0]
        func_name = "unknown"
        m = re.search(r'\b(\w+)\s*\([^)]*\)\s*\{', line)
        if m:
            func_name = m.group(1)

        # Count patterns in function body (simplified: next 100 lines)
        func_content = content[match.end():match.end() + 5000]
        func_counts = {}
        for pattern, name in MACHINE_PATTERNS:
            func_counts[name] = len(re.findall(pattern, func_content))

        results["functions"].append({
            "name": func_name,
            "counts": func_counts,
            "total_machine": sum(func_counts.values()),
        })

    # Rank functions by total machine patterns
    results["functions"].sort(key=lambda f: f["total_machine"], reverse=True)

    # Overall score (lower is better)
    total_machine = sum(results["counts"].values())
    results["total_machine"] = total_machine
    results["score"] = total_machine / max(1, len(lines)) * 1000  # per 1000 lines

    return results


def scan_directory(dirpath: Path) -> List[Dict]:
    """Scan all .cpp/.h files in directory."""
    results = []
    for ext in ("*.cpp", "*.h", "*.hpp"):
        for file in dirpath.rglob(ext):
            result = scan_file(file)
            if "error" not in result:
                results.append(result)
    return results


def main():
    ap = argparse.ArgumentParser(description="Phase 2 cleanup tooling - rank files by machine-code-ness")
    ap.add_argument("path", nargs="?", help="Specific file or directory to analyze")
    ap.add_argument("--list", action="store_true", help="List all files ranked by machine-code-ness")
    ap.add_argument("--json", action="store_true", help="JSON output")
    ap.add_argument("--focus", choices=["offsets", "placeholders", "names", "casts", "all"], default="all",
                    help="Focus on specific metric category")
    args = ap.parse_args()

    if args.path:
        target = Path(args.path)
        if target.is_file():
            result = scan_file(target)
        else:
            results = scan_directory(target)
            results.sort(key=lambda r: r["score"], reverse=True)
            result = {"files": results}
    elif args.list:
        all_results = []
        for src_dir in SRC_DIRS:
            if src_dir.exists():
                all_results.extend(scan_directory(src_dir))
        all_results.sort(key=lambda r: r["score"], reverse=True)
        result = {"files": all_results}
    else:
        ap.print_help()
        return 1

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        # Human-readable output
        if "files" in result:
            print(f"{'Score':>8} {'File':<60} {'Offsets':>6} {'Placeholders':>12} {'Names':>6} {'Casts':>6}")
            print("-" * 110)
            for f in result["files"][:50]:
                c = f["counts"]
                print(f"{f['score']:>8.1f} {f['file']:<60} {c.get('byte_offset',0)+c.get('raw_offset',0):>6} "
                      f"{c.get('fun_placeholder',0)+c.get('dat_placeholder',0)+c.get('c_placeholder',0)+c.get('vobject_placeholder',0)+c.get('standin_type',0):>12} "
                      f"{c.get('t_var',0)+c.get('param_var',0)+c.get('ivar_var',0)+c.get('uvar_var',0)+c.get('local_hex',0)+c.get('in_reg',0):>6} "
                      f"{c.get('builtin_cast',0):>6}")
        else:
            f = result
            print(f"File: {f['file']}")
            print(f"Score: {f['score']:.1f}")
            print(f"Counts: {json.dumps(f['counts'], indent=2)}")
            if f.get('functions'):
                print(f"\nTop functions by machine-code-ness:")
                for func in f['functions'][:10]:
                    print(f"  {func['name']}: {func['total_machine']} patterns")

    return 0


if __name__ == "__main__":
    sys.exit(main())