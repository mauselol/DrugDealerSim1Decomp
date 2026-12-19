#!/usr/bin/env python3
"""
prove.py - Full semantic equivalence proof for DDS1 decompilation.
Wraps: 21-relocated-match.py (COFF relocation patching) + in-image differential (Unicorn).

Usage:
    python scripts/prove.py 0x14091f350 --pack packs/main/0x14091f350 --record --json

On success: writes equivalent/0xADDR.json proof artifact + equivalent.txt line
Exit codes: 0=VERIFIED, 1=REFUTED, 2=UNKNOWN/ERROR, 3=UNCHECKABLE
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Optional

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
EQUIV_DIR = ROOT / "equivalent"
EQUIV_TXT = ROOT / "equivalent.txt"
CHECK_PY = HERE / "check.py"
RELOCATED_MATCH = HERE / "21-relocated-match.py"
EMULATE_FUNC = HERE / "emulate_func.py"

EXE_PATH = Path(r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe")


def load_pack(pack_dir: Path) -> Dict:
    f = pack_dir / "pack.json"
    if not f.exists():
        raise FileNotFoundError(f"pack.json not found in {pack_dir}")
    return json.loads(f.read_text(encoding="utf-8"))


def run_check(source_path: Path, pack_dir: Path) -> Dict:
    """Run check.py and return parsed JSON result."""
    # Use absolute paths
    source_abs = source_path.resolve()
    pack_abs = pack_dir.resolve()
    cmd = [sys.executable, str(CHECK_PY), str(source_abs), "--pack", str(pack_abs), "--json", "--quick-check"]
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=ROOT)
    try:
        return json.loads(result.stdout.strip())
    except json.JSONDecodeError:
        return {
            "status": "ERROR",
            "reason": f"check.py output not JSON: {result.stdout[:200]}",
            "diff_bytes": 0,
        }


def run_relocated_match(exe_path: Path, addr: int, size: int, obj_path: Path) -> Dict:
    """Run 21-relocated-match.py and return parsed JSON result."""
    import tempfile
    obj_abs = obj_path.resolve()
    with tempfile.NamedTemporaryFile(mode='w', suffix='.json', delete=False) as tf:
        json_path = tf.name
    try:
        cmd = [
            sys.executable, str(RELOCATED_MATCH),
            str(exe_path), hex(addr), str(size), str(obj_abs),
            "--json", json_path,
            "--no-hex"
        ]
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=ROOT)
        # Read JSON from file
        try:
            with open(json_path, 'r') as f:
                return json.load(f)
        except (json.JSONDecodeError, FileNotFoundError):
            return {
                "verdict": "UNKNOWN",
                "reason": f"relocated-match output not JSON: {result.stdout[:200]}",
            }
    finally:
        try:
            os.unlink(json_path)
        except:
            pass


def run_in_image_differential(addr: int, orig_bytes: bytes, cand_bytes: bytes, pack: Dict) -> Dict:
    """Run in-image differential using emulator (from emulate_func.py)."""
    try:
        sys.path.insert(0, str(HERE))
        from emulate_func import run_emulator_on_candidate, compare_emulator_results
    except ImportError:
        return {"status": "UNKNOWN", "reason": "emulator not available"}

    exe_path = str(EXE_PATH)
    num_cases = 8

    # Run original
    orig_results = run_emulator_on_candidate(addr, orig_bytes, num_cases, exe_path)
    # Run candidate
    cand_results = run_emulator_on_candidate(addr, cand_bytes, num_cases, exe_path)

    return compare_emulator_results(orig_results, cand_results)


def extract_candidate_bytes(source_path: Path, pack: Dict) -> bytes:
    """Compile source and extract .text$mn bytes."""
    source_abs = source_path.resolve()
    obj = source_path.with_suffix(".obj")
    cand_bin = source_path.with_suffix(".cand.bin")

    # Try primary flags, then accept_also
    for flag_set in [pack["flags"]] + pack.get("accept_also", []):
        cmd = [str(HERE / "compile.bat"), str(source_abs), str(obj.resolve())] + flag_set
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=120, cwd=ROOT)
        if result.returncode == 0:
            break
    else:
        raise RuntimeError("Compilation failed with all flag sets")

    # Extract .text$mn
    extract_script = HERE / "extract_text_section.py"
    result = subprocess.run(
        [sys.executable, str(extract_script), str(obj.resolve()), str(cand_bin.resolve())],
        capture_output=True, text=True, timeout=30
    )
    if result.returncode != 0:
        raise RuntimeError(f"Failed to extract .text*: {result.stderr}")

    return cand_bin.read_bytes()


def load_original_bytes(pack_dir: Path, pack: Dict) -> bytes:
    """Load original function bytes."""
    orig_file = pack_dir / "original.bin"
    if orig_file.exists():
        return orig_file.read_bytes()

    # Fallback: extract from EXE
    addr = int(pack["address"], 0) if isinstance(pack["address"], str) else pack["address"]
    size = pack["size"]
    extract_script = HERE / "12-extract-func-bytes.py"
    result = subprocess.run(
        [sys.executable, str(extract_script), str(EXE_PATH), hex(addr), str(size), str(orig_file)],
        capture_output=True, text=True, timeout=30
    )
    if result.returncode != 0:
        raise RuntimeError(f"Failed to extract original bytes: {result.stderr}")
    return orig_file.read_bytes()


def main():
    ap = argparse.ArgumentParser(description="Full semantic equivalence proof for DDS1")
    ap.add_argument("address", help="Function address (e.g., 0x14091f350)")
    ap.add_argument("--pack", type=Path, required=True, help="Pack directory")
    ap.add_argument("--source", type=Path, help="Source file (default: pack_dir/starter.cpp)")
    ap.add_argument("--record", action="store_true", help="Record proof to equivalent/ and equivalent.txt")
    ap.add_argument("--json", action="store_true", help="JSON output")
    args = ap.parse_args()

    addr = int(args.address, 0)
    pack_dir = args.pack
    pack = load_pack(pack_dir)

    if args.source:
        source_path = args.source
    else:
        source_path = pack_dir / "starter.cpp"

    if not source_path.exists():
        result = {"status": "ERROR", "reason": f"Source not found: {source_path}"}
        print(json.dumps(result) if args.json else result["reason"])
        return 2

    # 1. Run check.py to verify it compiles and get candidate bytes
    print("Running check.py...")
    check_result = run_check(source_path, pack_dir)
    if check_result.get("status") not in ("MATCH", "EQUIVALENT", "DIFFERS"):
        result = {"status": "ERROR", "reason": f"check.py failed: {check_result}"}
        print(json.dumps(result) if args.json else result["reason"])
        return 2

    # 2. Extract candidate bytes
    print("Extracting candidate bytes...")
    try:
        cand_bytes = extract_candidate_bytes(source_path, pack)
    except Exception as e:
        result = {"status": "ERROR", "reason": f"Failed to extract candidate: {e}"}
        print(json.dumps(result) if args.json else result["reason"])
        return 2

    # 3. Load original bytes
    print("Loading original bytes...")
    try:
        orig_bytes = load_original_bytes(pack_dir, pack)
    except Exception as e:
        result = {"status": "ERROR", "reason": f"Failed to load original: {e}"}
        print(json.dumps(result) if args.json else result["reason"])
        return 2

    # 4. Run 21-relocated-match.py (COFF relocation patching)
    print("Running relocated-match...")
    obj = source_path.with_suffix(".obj")
    relocated_result = run_relocated_match(EXE_PATH, addr, pack["size"], obj)

    # 5. Run in-image differential (Unicorn emulator)
    print("Running in-image differential...")
    try:
        diff_result = run_in_image_differential(addr, orig_bytes, cand_bytes, pack)
    except Exception as e:
        print(f"  [WARN] In-image differential failed: {e}")
        diff_result = {"status": "UNKNOWN", "reason": f"emulator failed: {e}"}

    # 6. Determine verdict
    verdict = "UNKNOWN"
    reason = ""
    details = {
        "check_result": check_result,
        "relocated_match": relocated_result,
        "differential": diff_result,
    }

    if diff_result.get("status") == "EQUIVALENT":
        verdict = "VERIFIED"
        reason = "In-image differential: 8/8 cases match (rax, xmm0, memory writes, callee args)"
    elif diff_result.get("status") == "DIFFERS":
        verdict = "REFUTED"
        reason = f"Differential failed: {diff_result.get('reason', 'unknown')}"
    elif relocated_result.get("verdict") == "RELOCATED_MATCH":
        verdict = "VERIFIED"
        reason = "Relocated match: all bytes match after COFF relocation patching"
    elif relocated_result.get("verdict") == "RELOCATED_MISMATCH":
        verdict = "REFUTED"
        reason = f"Relocated mismatch: {relocated_result.get('first_diff', 'unknown')}"
    elif check_result.get("status") == "MATCH":
        verdict = "VERIFIED"
        reason = "Byte-exact match"
    else:
        verdict = "UNKNOWN"
        reason = "Could not determine equivalence"

    result = {
        "status": verdict,
        "reason": reason,
        "address": f"0x{addr:x}",
        "size": pack["size"],
        "details": details,
    }

    # 7. Record proof if requested
    if args.record and verdict == "VERIFIED":
        EQUIV_DIR.mkdir(parents=True, exist_ok=True)
        proof_file = EQUIV_DIR / f"0x{addr:x}.json"
        proof_data = {
            "address": f"0x{addr:x}",
            "size": pack["size"],
            "verdict": verdict,
            "reason": reason,
            "kit_version": pack.get("kit_version", "unknown"),
            "check_result": check_result,
            "relocated_match": relocated_result,
            "differential": diff_result,
            "timestamp": __import__("datetime").datetime.now(__import__("datetime").timezone.utc).isoformat(),
        }
        proof_file.write_text(json.dumps(proof_data, indent=2), encoding="utf-8")
        print(f"Proof recorded: {proof_file}")

        # Append to equivalent.txt
        with open(EQUIV_TXT, "a", encoding="utf-8") as f:
            f.write(f"0x{addr:x} {pack['size']} semantic {reason}\n")
        print(f"Appended to {EQUIV_TXT}")

    if args.json:
        print(json.dumps(result, indent=2))
    else:
        print(f"VERDICT: {verdict} - {reason}")

    exit_codes = {"VERIFIED": 0, "REFUTED": 1, "UNKNOWN": 2, "ERROR": 2}
    return exit_codes.get(verdict, 2)


if __name__ == "__main__":
    sys.exit(main())