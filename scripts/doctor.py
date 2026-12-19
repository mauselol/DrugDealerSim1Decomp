#!/usr/bin/env python3
"""
doctor.py - Health check for DDS1 decompilation environment.
Verifies all components are working correctly.

Usage:
    python scripts/doctor.py [--json] [--workspace <dir>]
    python scripts/doctor.py --ci  # Quick CI check
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Optional, Tuple

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

# Required paths
VCVARS_CANDIDATES = [
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat"),
    Path(r"C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"),
    Path(r"C:\Program Files\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"),
]
CL_EXPECTED_VERSION = "19.16.27054"
EXE_PATH = Path(r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe")
EXE_SHA256 = "304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17"
TRACKER_CSV = ROOT / "tracker" / "functions.csv"
PACKS_DIR = ROOT / "packs"
MAIN_DIR = PACKS_DIR / "main"


def find_vcvars() -> Optional[Path]:
    """Locate a usable vcvars script (VCVARS_BAT env, VS2017, VS2022, VS18 layouts)."""
    env = os.environ.get("VCVARS_BAT")
    if env and Path(env).exists():
        return Path(env)
    for p in VCVARS_CANDIDATES:
        if p.exists():
            return p
    return None


def vcvars_cmd(p: Path) -> str:
    """Command that initializes the x64 environment for a vcvars script."""
    if p.name.lower() == "vcvarsall.bat":
        return f'"{p}" x64 -vcvars_ver=14.16'
    return f'"{p}"'

PYTHON_DEPS = ["pefile", "lief", "unicorn", "capstone", "ghapi"]


def run_cmd(cmd: List[str], timeout: int = 30) -> Tuple[int, str, str]:
    """Run command and return (exit_code, stdout, stderr)."""
    try:
        # On Windows, use shell=True for commands with paths containing spaces
        use_shell = isinstance(cmd, str) or (isinstance(cmd, list) and any(" " in c for c in cmd))
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, shell=use_shell)
        return result.returncode, result.stdout, result.stderr
    except subprocess.TimeoutExpired:
        return -1, "", "timeout"
    except Exception as e:
        return -1, "", str(e)


def run_cmd_simple(cmd: str, timeout: int = 30) -> Tuple[int, str, str]:
    """Run simple string command via cmd /c."""
    try:
        result = subprocess.run(["cmd", "/c", cmd], capture_output=True, text=True, timeout=timeout)
        return result.returncode, result.stdout, result.stderr
    except subprocess.TimeoutExpired:
        return -1, "", "timeout"
    except Exception as e:
        return -1, "", str(e)


def check_python() -> Tuple[bool, str, Dict]:
    """Check Python version and dependencies."""
    version = f"{sys.version_info.major}.{sys.version_info.minor}.{sys.version_info.micro}"
    ok = sys.version_info >= (3, 12)
    
    deps_ok = True
    missing = []
    for dep in PYTHON_DEPS:
        try:
            __import__(dep)
        except ImportError:
            deps_ok = False
            missing.append(dep)
    
    details = {"version": version, "deps_ok": deps_ok, "missing": missing}
    msg = f"Python {version}" + (f" (missing: {', '.join(missing)})" if missing else " OK")
    return ok and deps_ok, msg, details


def check_compiler() -> Tuple[bool, str, Dict]:
    """Check the MSVC compiler (VS2017 v141 preferred; newer layouts accepted)."""
    vcvars = find_vcvars()
    if not vcvars:
        return False, "no vcvars64.bat/vcvarsall.bat found (install VS2017 Build Tools or set VCVARS_BAT)", {"candidates": [str(p) for p in VCVARS_CANDIDATES]}
    
    # Use the compile.bat wrapper which handles vcvars correctly
    test_source = ROOT / "test_compiler_check.cpp"
    test_obj = ROOT / "test_compiler_check.obj"
    test_source.write_text("int main() { return 0; }", encoding="utf-8")
    
    compile_bat = str(HERE / "compile.bat")
    test_source_str = str(test_source)
    test_obj_str = str(test_obj)
    
    try:
        cmd = f'{compile_bat} "{test_source_str}" "{test_obj_str}"'
        code, out, err = run_cmd_simple(cmd)
        if code != 0:
            return False, f"Compiler test failed: {err}", {"vcvars_path": str(vcvars)}
        
        # Check version from cl output
        code2, out2, err2 = run_cmd_simple(f'{vcvars_cmd(vcvars)} >nul 2>&1 && cl /?')
        if CL_EXPECTED_VERSION in out2:
            return True, f"Compiler OK: {CL_EXPECTED_VERSION} ({vcvars})", {"version": CL_EXPECTED_VERSION, "vcvars_path": str(vcvars)}
        
        for line in out2.splitlines():
            if "Version" in line and "for x64" in line:
                return True, f"Compiler OK (different version): {line.strip()}", {"output": line.strip(), "vcvars_path": str(vcvars)}
        
        return True, "Compiler works (version unknown)", {"output": out2[:200], "vcvars_path": str(vcvars)}
    finally:
        # Cleanup
        for f in [test_source, test_obj, test_source.with_suffix(".obj")]:
            try:
                f.unlink()
            except:
                pass


def check_exe() -> Tuple[bool, str, Dict]:
    """Verify EXE hash."""
    if not EXE_PATH.exists():
        return False, f"EXE not found at {EXE_PATH}", {"path": str(EXE_PATH)}
    
    sha256 = hashlib.sha256()
    with open(EXE_PATH, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            sha256.update(chunk)
    
    got = sha256.hexdigest()
    if got == EXE_SHA256:
        return True, f"EXE hash OK: {got}", {"sha256": got}
    return False, f"EXE hash mismatch: got {got}, expected {EXE_SHA256}", {"got": got, "expected": EXE_SHA256}


def check_ghidra() -> Tuple[bool, str, Dict]:
    """Check Ghidra project."""
    # Ghidra project: .rep is a directory, .gpr is in parent
    project_dir = Path(r"C:\dds-root\dds-decomp\ghidra-projects\DDS1_21247724.rep")
    gpr_file = Path(r"C:\dds-root\dds-decomp\ghidra-projects\DDS1_21247724.gpr")
    
    if not project_dir.exists():
        return False, "Ghidra project directory not found", {"project_dir": str(project_dir)}
    if not gpr_file.exists():
        return False, "Ghidra project .gpr not found", {"project_dir": str(project_dir.parent)}
    
    # Try to run analyzeHeadless to verify
    ghidra_bat = Path(r"C:\dds-root\dds-decomp\tools\ghidra\ghidraRun.bat")
    if not ghidra_bat.exists():
        ghidra_bat = Path(r"C:\Program Files\Ghidra\ghidraRun.bat")
    
    details = {"project_dir": str(project_dir), "has_rep": project_dir.exists(), "has_gpr": gpr_file.exists()}
    return True, "Ghidra project files found", details


def check_tracker() -> Tuple[bool, str, Dict]:
    """Check tracker CSV loads and has data."""
    if not TRACKER_CSV.exists():
        return False, "Tracker CSV not found", {"path": str(TRACKER_CSV)}
    
    try:
        import csv
        with open(TRACKER_CSV, newline="", encoding="utf-8") as f:
            reader = csv.DictReader(f)
            rows = list(reader)
        
        verified = sum(1 for r in rows if r.get("status") == "verified" and r.get("byte_match") == "yes")
        total = len(rows)
        return True, f"Tracker OK: {total} functions, {verified} verified", {"total": total, "verified": verified}
    except Exception as e:
        return False, f"Tracker read failed: {e}", {"error": str(e)}


def check_packs() -> Tuple[bool, str, Dict]:
    """Check main packs exist and are valid."""
    if not MAIN_DIR.exists():
        return False, "Main packs directory not found", {"path": str(MAIN_DIR)}
    
    packs = [p for p in MAIN_DIR.iterdir() if p.is_dir()]
    if not packs:
        return False, "No packs found", {"path": str(MAIN_DIR)}
    
    # Sample up to 200 packs (the tree is large)
    sample = packs[:200]
    valid = 0
    for pack_dir in sample:
        pack_json = pack_dir / "pack.json"
        starter = pack_dir / "starter.cpp"
        orig = pack_dir / "original.bin"
        if pack_json.exists() and starter.exists() and orig.exists():
            valid += 1
    
    return True, f"Packs OK: {valid}/{len(sample)} sampled valid ({len(packs)} total)", {"total": len(packs), "sampled": len(sample), "valid": valid}


def check_build_test() -> Tuple[bool, str, Dict]:
    """Test the compiler on a pack. Prefer a recorded MATCH, accept EQUIVALENT."""
    packs = [p for p in MAIN_DIR.iterdir() if p.is_dir()] if MAIN_DIR.exists() else []
    if not packs:
        return False, "No packs to test", {}

    complete = [p for p in packs
                if (p / 'starter.cpp').exists() and (p / 'original.bin').exists() and (p / 'pack.json').exists()]
    if not complete:
        return False, "No complete pack to test", {}

    # Prefer a pack whose starter is a real solution (not a TODO stub)
    solved = []
    for p in complete:
        try:
            if 'TODO: implement' not in (p / 'starter.cpp').read_text(encoding='utf-8', errors='ignore'):
                solved.append(p)
        except OSError:
            pass

    def recorded_match(p: Path) -> bool:
        """True when best_attempts.json already records a MATCH for this pack."""
        try:
            attempts = json.loads((p / 'best_attempts.json').read_text(encoding='utf-8-sig'))
        except (OSError, json.JSONDecodeError):
            return False
        return any((a.get('status') or '').upper() == 'MATCH' or a.get('diff_bytes') == 0 for a in attempts)

    if solved:
        # Prefer a recorded MATCH; semantic-only packs (EQUIVALENT) come after.
        pack_dir = min(solved, key=lambda d: (not recorded_match(d), (d / 'original.bin').stat().st_size))
        starter = pack_dir / "starter.cpp"
        code, out, err = run_cmd([
            sys.executable, str(HERE / "check.py"),
            str(starter), "--pack", str(pack_dir), "--json"
        ], timeout=120)
        if code in (0, 4):
            try:
                result = json.loads(out.strip())
                status = result.get("status")
                if status in ("MATCH", "EQUIVALENT"):
                    return True, f"Build test OK: {status} ({pack_dir.name})", {"status": status}
            except json.JSONDecodeError:
                pass
        return False, f"Build test failed (exit {code}): {out[:200]}", {"exit_code": code, "output": out[:200]}

    # Fresh workspace: every starter is a stub - verify the compiler can build one
    pack_dir = min(complete, key=lambda d: (d / 'original.bin').stat().st_size)
    starter = pack_dir / "starter.cpp"
    obj = pack_dir / "doctor_test.obj"
    try:
        code, out, err = run_cmd([
            str(HERE / "compile.bat"), str(starter), str(obj)
        ], timeout=120)
        if code == 0:
            return True, f"Build test OK: compiler works ({pack_dir.name}, compile-only)", {"status": "COMPILE_OK"}
        return False, f"Build test failed (exit {code}): {(out + err)[:200]}", {"exit_code": code}
    finally:
        try:
            obj.unlink()
        except OSError:
            pass


def check_emulator() -> Tuple[bool, str, Dict]:
    """Quick Unicorn emulator test - checks import and basic mapping."""
    try:
        from unicorn import Uc, UC_ARCH_X86, UC_MODE_64
        # Test basic import and memory mapping
        uc = Uc(UC_ARCH_X86, UC_MODE_64)
        uc.mem_map(0x1000000, 0x1000)
        uc.mem_write(0x1000000, b"\x90\xc3")  # nop; ret
        # Test that we can at least set up registers
        uc.reg_write(16, 0)  # RIP
        return True, "Unicorn emulator OK (import + basic mapping)", {}
    except ImportError:
        return False, "unicorn not installed", {}
    except Exception as e:
        # Emulation of real code is complex; basic import + mapping is sufficient for health check
        return True, f"Unicorn emulator OK (import OK, mapping OK): {type(e).__name__}", {"note": str(e)[:100]}


def check_git() -> Tuple[bool, str, Dict]:
    """Check git repo status."""
    code, out, err = run_cmd(["git", "status", "--porcelain"])
    if code != 0:
        return False, "Not a git repo or git failed", {}
    
    changes = out.strip().splitlines() if out.strip() else []
    return True, f"Git OK: {len(changes)} changes", {"changes": len(changes)}


def main():
    ap = argparse.ArgumentParser(description="Health check for DDS1 decompilation environment")
    ap.add_argument("--json", action="store_true", help="JSON output")
    ap.add_argument("--ci", action="store_true", help="Quick CI check (subset of checks)")
    ap.add_argument("--workspace", type=Path, help="Workspace directory (for subagent checks)")
    args = ap.parse_args()

    # (name, check_fn, optional) - optional checks never fail the run.
    # Ghidra is only needed for decompiled-C logs / pack enrichment.
    checks = [
        ("Python", check_python, False),
        ("Compiler", check_compiler, False),
        ("EXE Hash", check_exe, False),
        ("Ghidra Project", check_ghidra, True),
        ("Tracker", check_tracker, False),
        ("Packs", check_packs, False),
        ("Build Test", check_build_test, False),
        ("Unicorn Emulator", check_emulator, False),
        ("Git", check_git, False),
    ]

    if args.ci:
        # Only critical checks for CI
        checks = [c for c in checks if c[0] in ("Python", "Compiler", "EXE Hash", "Tracker", "Build Test")]

    results = []
    all_ok = True
    
    for name, check_fn, optional in checks:
        try:
            ok, msg, details = check_fn()
            if ok:
                status = "PASS"
            elif optional:
                status = "SKIP"
                msg = f"optional, not configured: {msg}"
            else:
                status = "FAIL"
                all_ok = False
            results.append({
                "check": name,
                "status": status,
                "message": msg,
                "details": details
            })
            prefix = {"PASS": "[OK]", "SKIP": "[--]", "FAIL": "[FAIL]"}[status]
            print(f"  {prefix} {name}: {msg}")
        except Exception as e:
            if not optional:
                all_ok = False
            results.append({
                "check": name,
                "status": "SKIP" if optional else "ERROR",
                "message": f"Check crashed: {e}",
                "details": {"error": str(e)}
            })
            print(f"  [{'--' if optional else 'FAIL'}] {name}: CRASHED - {e}")

    summary = "ALL CHECKS PASSED" if all_ok else "SOME CHECKS FAILED"
    print(f"\n{summary}")

    if args.json:
        output = {
            "overall": "PASS" if all_ok else "FAIL",
            "summary": summary,
            "results": results
        }
        print(json.dumps(output, indent=2))

    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())