#!/usr/bin/env python3
"""
bootstrap.py - One-command full environment setup for DDS1 decompilation.
Installs/verifies all dependencies, creates directory structure, downloads tools,
imports EXE into Ghidra, runs analysis, generates packs.

Usage:
    python scripts/bootstrap.py --verify-only   # Check what's missing
    python scripts/bootstrap.py                 # Do everything
    python scripts/bootstrap.py --ci            # Minimal setup for CI (compiler + packs only)
"""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import urllib.request
from pathlib import Path
from typing import Dict, List, Tuple, Optional

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

# Required versions
REQUIRED_PYTHON = (3, 12)
CL_EXPECTED_VERSION = "19.16.27054"
GHIDRA_VERSION = "12.2"
JDK_VERSION = "25"


def find_vcvars() -> Optional[str]:
    """Locate a usable vcvars64.bat (VS2017 first, then newer layouts)."""
    candidates = [
        r"C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat",
        r"C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat",
        r"C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat",
        r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat",
    ]
    for c in candidates:
        if Path(c).exists():
            return c
    return os.environ.get("VCVARS_BAT")

VCVARS_PATH = find_vcvars()

# Steam: find the install among all library folders
def find_steam_game() -> Optional[Path]:
    """Locate the DDS1 install across Steam libraries."""
    rel = Path("steamapps") / "common" / "DrugDealerSimulator"
    bases = [Path(r"C:\Program Files (x86)\Steam")]
    vdf = bases[0] / "steamapps" / "libraryfolders.vdf"
    if vdf.exists():
        import re as _re
        for m in _re.finditer(r'"path"\s+"([^"]+)"', vdf.read_text(encoding="utf-8", errors="ignore")):
            p = Path(m.group(1).replace("\\\\", "\\"))
            if p not in bases:
                bases.append(p)
    for b in bases:
        cand = b / rel
        if cand.exists():
            return cand
    return None

STEAM_GAME_DIR = find_steam_game()

# Paths (DDS_ROOT configurable via env var)
DDS_ROOT = Path(os.environ.get("DDS_ROOT", r"C:\dds-root\dds-decomp"))
EXE_PATH = DDS_ROOT / "work" / "exe-copy" / "DrugDealerSimulator-Win64-Shipping.exe"
EXE_SHA256 = "304a6bcfa9d9cba5ac706618483eeb844fcef5a0fdfe76be91727c58f559ae17"
GHIDRA_PROJECT_DIR = DDS_ROOT / "ghidra-projects" / "DDS1_21247724"

# Tool download URLs (hash-verified)
TOOLS = {
    "ghidra": {
        "url": "https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip",
        "sha256": "2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67",
        "extract_to": DDS_ROOT / "tools" / "ghidra",
    },
    "jdk": {
        "url": "https://download.oracle.com/java/25/latest/jdk-25_windows-x64_bin.zip",
        # No pin: the URL serves the current JDK 25 build, so any hash would go stale.
        # _verify_download() warns and skips verification while this stays a placeholder.
        "sha256": "d41d8cd98f00b204e9800998ecf8427e",  # placeholder
        "extract_to": DDS_ROOT / "tools" / "jdk",
    },
}

PYTHON_DEPS = ["pefile", "lief", "unicorn", "capstone", "ghapi"]


def run_cmd(cmd: List[str], cwd: Path = None, timeout: int = 300) -> Tuple[int, str, str]:
    """Run command and return (exit_code, stdout, stderr)."""
    print(f"  $ {' '.join(cmd)}")
    result = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, cwd=cwd)
    if result.stdout:
        print(f"  stdout: {result.stdout[:500]}")
    if result.stderr:
        print(f"  stderr: {result.stderr[:500]}")
    return result.returncode, result.stdout, result.stderr


def check_python() -> Tuple[bool, str]:
    """Check Python version."""
    version = sys.version_info[:2]
    if version >= REQUIRED_PYTHON:
        return True, f"Python {version[0]}.{version[1]} OK"
    return False, f"Python {version[0]}.{version[1]} < required {REQUIRED_PYTHON[0]}.{REQUIRED_PYTHON[1]}"


def install_python_deps() -> Tuple[bool, str]:
    """Install Python dependencies via pip."""
    for dep in PYTHON_DEPS:
        code, out, err = run_cmd([sys.executable, "-m", "pip", "install", dep])
        if code != 0:
            return False, f"Failed to install {dep}: {err}"
    return True, "Python dependencies installed"


def check_compiler() -> Tuple[bool, str]:
    """Check for a working MSVC compiler (VS2017 v141 preferred)."""
    if not VCVARS_PATH or not Path(VCVARS_PATH).exists():
        return False, "No vcvars64.bat found (install VS2017 Build Tools or set VCVARS_BAT)"
    
    # Test compiler version using the compile.bat wrapper (works reliably)
    test_source = ROOT / "test_compiler_check.cpp"
    test_obj = ROOT / "test_compiler_check.obj"
    test_source.write_text("int main() { return 0; }", encoding="utf-8")
    
    compile_bat = str(HERE / "compile.bat")
    test_source_str = str(test_source)
    test_obj_str = str(test_obj)
    
    try:
        cmd = [compile_bat, test_source_str, test_obj_str]
        code, out, err = run_cmd(cmd)
        if code != 0:
            return False, f"Compiler test failed: {err}"
        
        # Check version from cl output
        vcvars_str = str(VCVARS_PATH)
        code2, out2, err2 = run_cmd(["cmd", "/c", f'"{vcvars_str}" >nul 2>&1 && cl /?'])
        if CL_EXPECTED_VERSION in out2:
            return True, f"Compiler OK: {CL_EXPECTED_VERSION}"
        
        for line in out2.splitlines():
            if "Version" in line and "for x64" in line:
                return True, f"Compiler OK (different version): {line.strip()}"
        
        return True, "Compiler works (version unknown)"
    finally:
        # Cleanup
        for f in [test_source, test_obj, test_source.with_suffix(".obj")]:
            try:
                f.unlink()
            except:
                pass


def install_compiler() -> Tuple[bool, str]:
    """Download and install VS2017 Build Tools (requires manual step)."""
    print("  VS2017 Build Tools must be installed manually:")
    print("  1. Download from: https://visualstudio.microsoft.com/downloads/")
    print("  2. Select 'Build Tools for Visual Studio 2017'")
    print("  3. Install with 'VC++ 2017 v141 toolset (x86,x64)' workload")
    print("  4. Set VCVARS_BAT if it lands outside the standard 2017 path")
    return False, "Manual installation required"


def check_ghidra() -> Tuple[bool, str]:
    """Check Ghidra installation."""
    # Check both possible locations
    ghidra_path1 = DDS_ROOT / "tools" / "ghidra" / "ghidraRun.bat"
    ghidra_path2 = DDS_ROOT / "tools" / "ghidra-12.2" / "ghidra_12.2_PUBLIC" / "ghidraRun.bat"
    if ghidra_path1.exists() or ghidra_path2.exists():
        return True, "Ghidra found"
    return False, "Ghidra not found"


def _verify_download(path: Path, expected: str) -> Tuple[bool, str]:
    """Verify a downloaded archive when a real hash is pinned; warn on placeholder."""
    if not expected or set(expected) == {"0"} or expected == "d41d8cd98f00b204e9800998ecf8427e":
        return True, "hash not pinned - skipping verification (add the real SHA-256 to bootstrap.py TOOLS)"
    actual = hashlib.sha256(path.read_bytes()).hexdigest()
    if actual != expected:
        return False, f"hash mismatch: got {actual}, expected {expected}"
    return True, f"hash OK: {actual}"


def install_ghidra() -> Tuple[bool, str]:
    """Download and extract Ghidra."""
    tool = TOOLS["ghidra"]
    extract_to = tool["extract_to"]
    if extract_to.exists():
        return True, "Ghidra already extracted"
    
    print(f"  Downloading Ghidra from {tool['url']}...")
    try:
        zip_path = extract_to.parent / "ghidra.zip"
        urllib.request.urlretrieve(tool["url"], zip_path)
        
        ok, msg = _verify_download(zip_path, tool["sha256"])
        print(f"  {msg}")
        if not ok:
            zip_path.unlink(missing_ok=True)
            return False, f"Ghidra download rejected: {msg}"
        
        print("  Extracting...")
        shutil.unpack_archive(zip_path, extract_to)
        zip_path.unlink()
        return True, "Ghidra installed"
    except Exception as e:
        return False, f"Ghidra install failed: {e}"


def check_jdk() -> Tuple[bool, str]:
    """Check JDK installation."""
    jdk_path = DDS_ROOT / "tools" / "jdk"
    if jdk_path.exists() and any(jdk_path.iterdir()):
        return True, "JDK found"
    return False, "JDK not found"


def install_jdk() -> Tuple[bool, str]:
    """Download and extract JDK."""
    tool = TOOLS["jdk"]
    extract_to = tool["extract_to"]
    if extract_to.exists() and any(extract_to.iterdir()):
        return True, "JDK already extracted"
    
    print(f"  Downloading JDK from {tool['url']}...")
    try:
        zip_path = extract_to.parent / "jdk.zip"
        urllib.request.urlretrieve(tool["url"], zip_path)
        ok, msg = _verify_download(zip_path, tool["sha256"])
        print(f"  {msg}")
        if not ok:
            zip_path.unlink(missing_ok=True)
            return False, f"JDK download rejected: {msg}"
        print("  Extracting...")
        shutil.unpack_archive(zip_path, extract_to)
        zip_path.unlink()
        return True, "JDK installed"
    except Exception as e:
        return False, f"JDK install failed: {e}"


def create_directories() -> Tuple[bool, str]:
    """Create all required directory structure."""
    dirs = [
        DDS_ROOT / "tools",
        DDS_ROOT / "ghidra-projects",
        DDS_ROOT / "inventory",
        DDS_ROOT / "work" / "exe-copy",
        DDS_ROOT / "subagents",
        DDS_ROOT / "extracted",
        DDS_ROOT / "backups",
        ROOT / "packs" / "main",
        ROOT / "equivalent",
    ]
    for d in dirs:
        d.mkdir(parents=True, exist_ok=True)
    return True, "Directories created"


def verify_exe() -> Tuple[bool, str]:
    """Verify EXE hash."""
    if not EXE_PATH.exists():
        return False, f"EXE not found at {EXE_PATH}"
    
    sha256 = hashlib.sha256()
    with open(EXE_PATH, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            sha256.update(chunk)
    
    if sha256.hexdigest() == EXE_SHA256:
        return True, f"EXE hash OK: {EXE_SHA256}"
    return False, f"EXE hash mismatch! Got {sha256.hexdigest()}, expected {EXE_SHA256}"


def run_pak_inventory() -> Tuple[bool, str]:
    """Run pak inventory scripts."""
    if not STEAM_GAME_DIR:
        return False, "DrugDealerSimulator not found in any Steam library (install the game or edit the path)"
    pak_path = STEAM_GAME_DIR / "DrugDealerSimulator" / "Content" / "Paks" / "DrugDealerSimulator-WindowsNoEditor.pak"
    if not pak_path.exists():
        return False, f"Main pak not found at {pak_path}"
    scripts = [
        "03-inventory-game.ps1",
        ("05-pak-footer.py", [str(pak_path)]),
        ("06-pak-index-probe.py", [str(pak_path)]),
        ("07-pak-index-inventory.py", [str(pak_path), str(HERE / "inventory")]),
    ]
    for script in scripts:
        script_path = HERE / (script[0] if isinstance(script, tuple) else script)
        args = script[1] if isinstance(script, tuple) else []
        if script_path.suffix == ".ps1":
            code, out, err = run_cmd(["powershell", "-File", str(script_path)] + args, timeout=600)
        else:
            code, out, err = run_cmd([sys.executable, str(script_path)] + args, timeout=600)
        if code != 0:
            return False, f"{script_path.name} failed: {err}"
    return True, "Pak inventory complete"


def run_ghidra_prep() -> Tuple[bool, str]:
    """Import EXE into Ghidra project - only if no project exists yet."""
    project = GHIDRA_PROJECT_DIR
    if project.exists() and (project / "project.prp").exists():
        return True, f"Ghidra project already exists at {project} - import skipped (never overwritten)"
    script = HERE / "10-ghidra-prep.ps1"
    code, out, err = run_cmd(["powershell", "-File", str(script)], timeout=600)
    if code != 0:
        return False, f"Ghidra prep failed: {err}"
    return True, "Ghidra project imported"


def run_ghidra_analysis() -> Tuple[bool, str]:
    """Verify the Ghidra project is analyzed; run full analysis only if it is not."""
    if not GHIDRA_PROJECT_DIR.exists():
        return False, "Ghidra project not found - run the prep step first"
    # Cheap probe: if functions can be listed, analysis is already done
    script = HERE / "11b-ghidra-run-locked.ps1"
    code, out, err = run_cmd(["powershell", "-File", str(script), "ListSmallestFunctions.java"], timeout=600)
    if code == 0:
        return True, "Ghidra project already analyzed (probe OK) - analysis skipped"
    # Not analyzed: run the full auto-analysis on the existing project (long)
    ghidra = DDS_ROOT / "tools" / "ghidra-12.2" / "ghidra_12.2_PUBLIC" / "support" / "analyzeHeadless.bat"
    if not ghidra.exists():
        return False, f"Ghidra not found at {ghidra} - cannot run analysis"
    code, out, err = run_cmd([
        "powershell", "-File", str(HERE / "11b-ghidra-run-locked.ps1"),
    ], timeout=14400)
    if code != 0:
        return False, f"Ghidra analysis failed: {err[-300:]}"
    return True, "Ghidra analysis complete"


def generate_reflection_headers() -> Tuple[bool, str]:
    """Generate reflection stub headers."""
    # Check if reflection input exists
    reflection_input = Path(r"C:\dds-root\dds-decomp\inventory\reflection.jsonl")
    if not reflection_input.exists():
        return True, "Reflection input not found - skipping (run Ghidra reflection export first)"
    
    scripts = ["17-extract-reflection.py", "22-gen-headers.py"]
    for script in scripts:
        code, out, err = run_cmd([sys.executable, str(HERE / script)], timeout=300)
        if code != 0:
            return False, f"{script} failed: {err}"
    return True, "Reflection headers generated"


def generate_packs() -> Tuple[bool, str]:
    """Generate function packs."""
    code, out, err = run_cmd([sys.executable, str(HERE / "generate_packs.py"), "--all"], timeout=1800)
    if code != 0:
        return False, f"Pack generation failed: {err}"
    return True, "Function packs generated"


def run_doctor() -> Tuple[bool, str]:
    """Run health check."""
    code, out, err = run_cmd([sys.executable, str(HERE / "doctor.py")], timeout=120)
    if code != 0:
        return False, f"Health check failed: {err}"
    return True, "Health check passed"


def main():
    ap = argparse.ArgumentParser(description="One-command full environment setup for DDS1 decompilation")
    ap.add_argument("--verify-only", action="store_true", help="Only check what's missing, don't install")
    ap.add_argument("--ci", action="store_true", help="Minimal CI setup (compiler + packs only)")
    ap.add_argument("--skip-ghidra", action="store_true", help="Skip all Ghidra phases (optional - not needed to claim/solve)")
    args = ap.parse_args()

    print("=== DDS1 Decompilation Bootstrap ===\n")

    checks = [
        ("Python version", check_python, False),
        ("Compiler", check_compiler, False),
        # Ghidra/JDK are only needed for decompiled-C logs and pack enrichment;
        # claiming and solving work without them.
        ("Ghidra (optional)", check_ghidra, True),
        ("JDK (optional)", check_jdk, True),
        ("EXE hash", verify_exe, False),
        ("Directories", lambda: (True, "OK"), False),  # Always pass, create dirs later
    ]

    if args.verify_only:
        print("--- Verification Only ---")
        all_ok = True
        for name, check_fn, optional in checks:
            ok, msg = check_fn()
            if ok:
                status = "[OK]"
            elif optional:
                status = "[SKIP]"
                msg += " (optional - not needed to claim/solve)"
            else:
                status = "[FAIL]"
                all_ok = False
            print(f"  {status} {name}: {msg}")
        
        # Check Python deps
        for dep in PYTHON_DEPS:
            try:
                __import__(dep)
                print(f"  [OK] Python dep: {dep}")
            except ImportError:
                print(f"  [FAIL] Python dep: {dep} (missing)")
                all_ok = False
        
        print(f"\n{'All checks passed!' if all_ok else 'Some checks failed.'}")
        return 0 if all_ok else 1

    # Full bootstrap
    print("--- Creating directories ---")
    create_directories()

    print("\n--- Installing Python dependencies ---")
    ok, msg = install_python_deps()
    print(f"  {msg}")

    print("\n--- Checking compiler ---")
    ok, msg = check_compiler()
    if not ok:
        print(f"  [FAIL] {msg}")
        ok, msg = install_compiler()
        if not ok:
            print(f"  {msg}")
            return 1
    else:
        print(f"  [OK] {msg}")

    if not args.skip_ghidra:
        print("\n--- Installing Ghidra ---")
        ok, msg = install_ghidra()
        print(f"  {msg}")

        print("\n--- Installing JDK ---")
        ok, msg = install_jdk()
        print(f"  {msg}")
    else:
        print("\n--- Skipping Ghidra/JDK install (--skip-ghidra) ---")

    print("\n--- Verifying EXE ---")
    ok, msg = verify_exe()
    if not ok:
        print(f"  [FAIL] {msg}")
        print("  Please copy your Steam EXE to:", EXE_PATH)
        return 1
    print(f"  [OK] {msg}")

    if args.ci:
        print("\n--- CI mode: Generating packs only ---")
        ok, msg = generate_packs()
        print(f"  {msg}")
        if not ok:
            return 1
        print("\n=== CI Bootstrap Complete ===")
        return 0

    print("\n--- Running pak inventory ---")
    ok, msg = run_pak_inventory()
    print(f"  {msg}")
    if not ok:
        return 1

    if not args.skip_ghidra:
        print("\n--- Ghidra prep ---")
        ok, msg = run_ghidra_prep()
        print(f"  {msg}")
        if not ok:
            return 1

        print("\n--- Running Ghidra analysis (this takes a while) ---")
        ok, msg = run_ghidra_analysis()
        print(f"  {msg}")
        if not ok:
            return 1
    else:
        print("\n--- Skipping Ghidra prep/analysis (--skip-ghidra) ---")

    print("\n--- Generating reflection headers ---")
    ok, msg = generate_reflection_headers()
    print(f"  {msg}")
    if not ok:
        return 1

    print("\n--- Generating function packs ---")
    ok, msg = generate_packs()
    print(f"  {msg}")
    if not ok:
        return 1

    print("\n--- Running health check ---")
    ok, msg = run_doctor()
    print(f"  {msg}")
    if not ok:
        return 1

    print("\n=== Bootstrap Complete! ===")
    print("You can now run:")
    print("  python scripts/task.py --list --json")
    print("  python scripts/solve.py 0xADDR --auto")
    return 0


if __name__ == "__main__":
    sys.exit(main())