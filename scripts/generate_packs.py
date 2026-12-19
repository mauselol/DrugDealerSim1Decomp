#!/usr/bin/env python3
"""
generate_packs.py - One-time pack generator for DDS1 decompilation.
Creates function packs from Ghidra analysis, reflection data, and tracker.

Usage:
    # Generate all packs
    python scripts/generate_packs.py --all

    # Generate for specific addresses
    python scripts/generate_packs.py --addrs 0x140239520 0x14091f350

    # Dry run (no writes)
    python scripts/generate_packs.py --all --dry-run
"""
import argparse
import csv
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path
from typing import Dict, List, Optional, Tuple, Set

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
import os
DDS_ROOT = Path(os.environ.get("DDS_ROOT", r"C:\dds-root\dds-decomp"))

# Input files
CANDIDATES_CSV = DDS_ROOT / "inventory" / "candidates-open.csv"
TRACKER_CSV = ROOT / "tracker" / "functions.csv"
EXE_PATH = DDS_ROOT / "work" / "exe-copy" / "DrugDealerSimulator-Win64-Shipping.exe"
GHIDRA_PROJECT_DIR = DDS_ROOT / "ghidra-projects" / "DDS1_21247724"
REFLECTION_DIR = ROOT / "src" / "reconstructed" / "include"

# Output
PACKS_DIR = ROOT / "packs"
MAIN_DIR = PACKS_DIR / "main"

# Ghidra headless analyzer
GHIDRA_HEADLESS = str(DDS_ROOT / "tools" / "ghidra-12.2" / "ghidra_12.2_PUBLIC" / "support" / "analyzeHeadless.bat")
GHIDRA_SCRIPT_DIR = HERE / "ghidra_scripts"

# Default compiler flags
DEFAULT_FLAGS = ["/O2", "/GS-"]
ACCEPT_ALSO = [["/O2", "/GS-", "/Gs0"]]


def load_tracker() -> Dict[str, Dict]:
    """Load tracker CSV into dict by address."""
    tracker = {}
    if TRACKER_CSV.exists():
        with open(TRACKER_CSV, newline="", encoding="utf-8") as f:
            reader = csv.DictReader(f)
            for row in reader:
                addr = row.get("address", "").lower()
                if addr:
                    tracker[addr] = row
    return tracker


def load_candidates() -> List[Dict]:
    """Load candidates-open.csv."""
    candidates = []
    if CANDIDATES_CSV.exists():
        with open(CANDIDATES_CSV, newline="", encoding="utf-8") as f:
            # No header in CSV - use fieldnames
            reader = csv.DictReader(f, fieldnames=["address", "size", "name"])
            for row in reader:
                candidates.append(row)
    return candidates


def is_practice_function(addr: str, tracker: Dict) -> bool:
    """Deprecated: there is no practice category any more. Always False."""
    return False


_EXE_SECTIONS = None
_EXE_DATA = None


def _load_exe_sections():
    """Parse the PE section table once (read-only)."""
    global _EXE_SECTIONS, _EXE_DATA
    if _EXE_SECTIONS is not None:
        return
    import struct
    _EXE_DATA = EXE_PATH.read_bytes()
    data = _EXE_DATA
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsz = struct.unpack_from("<H", data, pe + 20)[0]
    imagebase = struct.unpack_from("<Q", data, pe + 24 + 24)[0]
    soff = pe + 24 + optsz
    secs = []
    for i in range(nsec):
        o = soff + i * 40
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", data, o + 8)
        secs.append((vaddr, vsize, raddr, rsize))
    _EXE_SECTIONS = (imagebase, secs)


def extract_original_bytes(addr: int, size: int, out_path: Path) -> bool:
    """Extract function bytes from the EXE (in-process; no subprocess per function)."""
    try:
        _load_exe_sections()
        imagebase, secs = _EXE_SECTIONS
        rva = addr - imagebase
        for vaddr, vsize, raddr, rsize in secs:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                delta = rva - vaddr
                if delta >= rsize:
                    return False
                buf = _EXE_DATA[raddr + delta: raddr + delta + size]
                out_path.write_bytes(buf)
                return len(buf) == size
        return False
    except Exception as e:
        print(f"  [WARN] Failed to extract bytes for 0x{addr:x}: {e}")
        return False


def run_ghidra_decompile_batch(addresses: List[int], output_dir: Path) -> bool:
    """Run Ghidra headless to decompile functions and export metadata."""
    # Create a Java script that exports function info
    script_path = output_dir / "ExportFunctions.java"
    script_content = f'''
import java.io.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import ghidra.util.task.*;

public class ExportFunctions {{
    public static void main(String[] args) throws Exception {{
        String outputDir = "{output_dir.toString().replace("\\\\", "\\\\\\\\")}";
        List<Long> addrs = Arrays.asList({", ".join(str(a) for a in addresses)});
        
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        decomp.setOptions(new DecompileOptions());
        
        FunctionManager fm = currentProgram.getFunctionManager();
        
        for (Long addr : addrs) {{
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(addr);
            Function func = fm.getFunctionAt(a);
            if (func == null) continue;
            
            // Decompile
            DecompileResults results = decomp.decompileFunction(func, 60, monitor);
            String cCode = results.getDecompiledFunction().getC();
            
            // Get callees
            List<String> callees = new ArrayList<>();
            for (Address callAddr : func.getCalledAddresses(monitor)) {{
                Function called = fm.getFunctionAt(callAddr);
                if (called != null) {{
                    callees.add(called.getName() + " " + callAddr.toString());
                }} else {{
                    callees.add("FUN_" + callAddr.toString().substring(2) + " " + callAddr.toString());
                }}
            }}
            
            // Get global references
            List<String> globals = new ArrayList<>();
            ReferenceManager rm = currentProgram.getReferenceManager();
            for (Reference ref : rm.getReferencesFrom(func.getBody())) {{
                if (ref.getReferenceType().isData()) {{
                    Address toAddr = ref.getToAddress();
                    Data data = currentProgram.getListing().getDataAt(toAddr);
                    String name = (data != null && data.getSymbol() != null) ? 
                        data.getSymbol().getName() : "DAT_" + toAddr.toString().substring(2);
                    globals.add(name + " " + toAddr.toString());
                }}
            }}
            
            // Get class layout (if method)
            Map<String, Object> classInfo = new HashMap<>();
            String parentNamespace = func.getParentNamespace().getName();
            if (!parentNamespace.isEmpty() && !parentNamespace.equals("global")) {{
                classInfo.put("class", parentNamespace);
                // Try to get vtable layout
                // This is complex - simplified for now
            }}
            
            // Write JSON
            Map<String, Object> out = new HashMap<>();
            out.put("address", "0x" + Long.toHexString(addr));
            out.put("name", func.getName());
            out.put("size", func.getBody().getNumAddresses());
            out.put("signature", func.getSignature().toString());
            out.put("decompilation", cCode);
            out.put("callees", callees);
            out.put("globals", globals);
            out.put("class_info", classInfo);
            
            String json = new org.json.JSONObject(out).toString(2);
            Files.write(Paths.get(outputDir, "0x" + Long.toHexString(addr) + ".json"), json.getBytes());
        }}
    }}
}}
'''
    script_path.write_text(script_content, encoding="utf-8")
    
    # Run Ghidra headless
    try:
        cmd = [
            GHIDRA_HEADLESS,
            str(GHIDRA_PROJECT_DIR.parent),
            GHIDRA_PROJECT_DIR.name,
            "-import", str(EXE_PATH),
            "-postScript", "ExportFunctions.java",
            str(output_dir),
            "-deleteProject"
        ]
        # This is slow - in practice, we'd run this once and cache results
        # For now, return False to indicate we need to use fallback
        print("  [INFO] Ghidra batch decompile not fully implemented - using fallback")
        return False
    except Exception as e:
        print(f"  [WARN] Ghidra batch failed: {e}")
        return False


def get_reflection_class_layout(class_name: str) -> Dict:
    """Extract class layout from reflection headers."""
    # Search for class definition in reflection headers
    layout = {}
    for header_file in REFLECTION_DIR.rglob("*.h"):
        try:
            content = header_file.read_text(encoding="utf-8", errors="ignore")
            # Look for class/struct definition
            pattern = rf"(?:class|struct)\s+{re.escape(class_name)}\s*(:[^{{]*?\{{|(\{{))"
            match = re.search(pattern, content)
            if match:
                # Extract members - simplified
                # In reality, this needs proper C++ parsing
                break
        except Exception:
            continue
    return layout


def infer_signature_from_decompilation(decomp: str, addr: int) -> Tuple[str, str]:
    """Infer function signature and name from decompilation."""
    # Try to extract signature from first few lines
    lines = decomp.split("\n")
    for line in lines[:10]:
        line = line.strip()
        if "(" in line and ")" in line and "{" not in line and ";" not in line:
            # Looks like a function signature
            return line, line.split("(")[0].strip().split()[-1] if " " in line.split("(")[0] else f"FUN_{addr:x}"
    return f"void FUN_{addr:x}()", f"FUN_{addr:x}"


def create_starter_cpp(addr: int, size: int, flags: List[str], signature: str, provenance: str, decompilation: str = "") -> str:
    """Generate starter.cpp template. Tries to use existing source from src/ if available."""
    addr_hex = f"0x{addr:x}"
    
    # Try to find existing source file in src/
    src_dirs = [
        Path(r"C:\drugdealersimdecomp\src\reconstructed"),
        Path(r"C:\drugdealersimdecomp\src"),
    ]
    
    existing_source = None
    for src_dir in src_dirs:
        if not src_dir.exists():
            continue
        # Look for file matching address pattern
        for cpp_file in src_dir.rglob("*.cpp"):
            if addr_hex.lower().replace("0x", "") in cpp_file.name.lower():
                existing_source = cpp_file.read_text(encoding="utf-8", errors="ignore")
                break
        if existing_source:
            break
    
    if existing_source:
        # Use existing source as starter
        lines = [
            f"// src: {provenance} {addr_hex}",
            f"// Original size: {size} bytes",
            f"// Flags: {' '.join(flags)}",
            f"// NOTE: Using existing source from {cpp_file.relative_to(Path(r'C:\drugdealersimdecomp')).as_posix()}",
            "",
        ]
        lines.append(existing_source)
        return "\n".join(lines)
    
    # Fallback to template
    lines = [
        f"// src: {provenance} {addr_hex}",
        f"// Original size: {size} bytes",
        f"// Flags: {' '.join(flags)}",
    ]
    if decompilation:
        for dline in decompilation.split("\n")[:30]:
            lines.append(f"// {dline}")
    else:
        lines.append(f"// TODO: implement FUN_{addr:x}")
        lines.append(f"// Original: <disassembly not available>")
    
    lines.append("")
    lines.append(signature.replace(";", "") + " {")
    lines.append("    // TODO: implement")
    lines.append("    return;")
    lines.append("}")
    
    return "\n".join(lines)


def create_pack_json(addr: int, size: int, flags: List[str], signature: str, provenance: str,
                     class_layout: Dict, callees: Dict, globals_dict: Dict) -> Dict:
    """Create pack.json metadata."""
    return {
        "address": f"0x{addr:x}",
        "size": size,
        "flags": flags,
        "accept_also": ACCEPT_ALSO,
        "signature": signature,
        "provenance": provenance,
        "class_layout": class_layout,
        "callees": callees,
        "globals": globals_dict,
        "standards_checklist": ["Q1", "Q3", "Q5", "Q9", "Q14"],
        "kit_version": "2026-12-18.1"
    }


VERIFIED_STATUSES = ("verified", "verified_semantic")


def process_function(addr: int, size: int, name: str, tracker: Dict, candidates: List[Dict],
                     dry_run: bool, force: bool = False) -> Tuple[bool, str]:
    """Process a single function - create its pack.

    Safety: verified functions are skipped (unless force), and existing pack
    files are never overwritten - only missing files are filled in.
    """
    addr_hex = f"0x{addr:x}"
    addr_key = addr_hex.lower()

    pack_dir = MAIN_DIR / addr_hex

    # Get tracker info
    tracker_row = tracker.get(addr_key, {})
    status = tracker_row.get("status", "unidentified")
    provenance = tracker_row.get("provenance", "ghidra")
    cls = tracker_row.get("class", "unknown")

    if status in VERIFIED_STATUSES and not force:
        return False, f"SKIP {addr_hex}: already {status} (use --force to regenerate)"

    if not dry_run:
        pack_dir.mkdir(parents=True, exist_ok=True)

    # Extract original bytes (never overwrite)
    orig_bin = pack_dir / "original.bin"
    if not dry_run and not orig_bin.exists():
        if not extract_original_bytes(addr, size, orig_bin):
            print(f"  [WARN] Could not extract bytes for {addr_hex}")
            # Create placeholder
            orig_bin.write_bytes(b"\x00" * size)
    
    # Get decompilation from Ghidra (fallback to placeholder)
    decompilation = f"// Ghidra decompilation not available in batch mode\n// Function: {name}\n// Address: 0x{addr:x}"
    signature, func_name = infer_signature_from_decompilation(decompilation, addr)
    
    # Infer class layout from tracker/name
    class_layout = {}
    if "::" in name:
        class_name = name.split("::")[0]
        class_layout = get_reflection_class_layout(class_name)
    
    # Infer callees/globals from candidates list (simplified)
    callees = {}
    globals_dict = {}
    
    # Create pack.json
    pack_json = create_pack_json(
        addr, size, DEFAULT_FLAGS, signature, provenance,
        class_layout, callees, globals_dict
    )
    
    # Create starter.cpp
    starter_cpp = create_starter_cpp(addr, size, DEFAULT_FLAGS, signature, provenance, decompilation)
    
    if not dry_run:
        # Never overwrite existing pack files - fill in missing ones only
        written = []
        for fname, content in (
            ("pack.json", json.dumps(pack_json, indent=2)),
            ("starter.cpp", starter_cpp),
            ("best_attempts.json", "[]"),
        ):
            f = pack_dir / fname
            if not f.exists():
                f.write_text(content, encoding="utf-8")
                written.append(fname)

        # Enrich with real disassembly if not present
        if (pack_dir / "original.bin").exists() and not (pack_dir / "original.asm").exists():
            try:
                from capstone import Cs, CS_ARCH_X86, CS_MODE_64
                md = Cs(CS_ARCH_X86, CS_MODE_64)
                data = (pack_dir / "original.bin").read_bytes()
                lines = [f"0x{ins.address:x}  {ins.mnemonic:<8s} {ins.op_str}"
                         for ins in md.disasm(data, addr)]
                (pack_dir / "original.asm").write_text(
                    f"; original.asm - real disassembly of original.bin ({len(data)} bytes)\n"
                    f"; generated by scripts/generate_packs.py (Capstone x86-64)\n\n"
                    + "\n".join(lines) + "\n", encoding="utf-8")
                written.append("original.asm")
            except ImportError:
                pass

    if not dry_run and written:
        return True, f"Pack created at {pack_dir} ({', '.join(written)})"
    return False, f"SKIP {addr_hex}: pack already complete"


def main():
    ap = argparse.ArgumentParser(description="Generate function packs for DDS1 decompilation")
    ap.add_argument("--all", action="store_true", help="Generate all packs")
    ap.add_argument("--addrs", nargs="+", help="Specific addresses to generate (e.g., 0x140239520)")
    ap.add_argument("--max", type=int, default=0, help="Maximum number of packs to generate (0 = all)")
    ap.add_argument("--dry-run", action="store_true", help="Don't write files, just show what would be done")
    ap.add_argument("--force", action="store_true", help="Regenerate even for verified functions / existing files")
    ap.add_argument("--ghidra", action="store_true", help="Use Ghidra for decompilation (slow)")
    args = ap.parse_args()

    if not args.all and not args.addrs:
        ap.print_help()
        return 1

    print("Loading tracker and candidates...")
    tracker = load_tracker()
    candidates = load_candidates()
    print(f"  Tracker: {len(tracker)} functions")
    print(f"  Candidates: {len(candidates)} functions")

    # Build address list
    addresses_to_process = []
    
    if args.addrs:
        for a in args.addrs:
            try:
                addr = int(a, 0)
                # Find size from candidates or tracker
                size = 0
                name = f"FUN_{addr:x}"
                for c in candidates:
                    if c.get("address", "").lower() == f"0x{addr:x}".lower():
                        size = int(c.get("size", 0))
                        name = c.get("name", name)
                        break
                if size == 0:
                    # Try tracker
                    tr = tracker.get(f"0x{addr:x}".lower())
                    if tr:
                        size = int(tr.get("size", 0))
                        name = tr.get("name", name)
                if size == 0:
                    print(f"  [WARN] No size found for {a}, skipping")
                    continue
                addresses_to_process.append((addr, size, name))
            except ValueError:
                print(f"  [WARN] Invalid address: {a}")
    elif args.all:
        # Smallest first: small functions are the tractable ones
        try:
            candidates.sort(key=lambda c: int(c.get("size", 0) or 0))
        except ValueError:
            pass
        for c in candidates:
            try:
                addr = int(c.get("address", "0"), 0)
                size = int(c.get("size", 0))
                name = c.get("name", f"FUN_{addr:x}")
                addresses_to_process.append((addr, size, name))
            except ValueError:
                continue

    if args.max > 0:
        addresses_to_process = addresses_to_process[:args.max]

    print(f"\nProcessing {len(addresses_to_process)} functions...")
    
    created = 0
    failed = 0
    for i, (addr, size, name) in enumerate(addresses_to_process):
        if i % 50 == 0:
            print(f"  Progress: {i}/{len(addresses_to_process)}")
        try:
            success, msg = process_function(addr, size, name, tracker, candidates, args.dry_run, args.force)
            if success:
                created += 1
            else:
                failed += 1
                print(f"  [FAIL] {hex(addr)}: {msg}")
        except Exception as e:
            failed += 1
            print(f"  [ERROR] {hex(addr)}: {e}")

    print(f"\nDone! Created: {created}, Failed: {failed}")
    if args.dry_run:
        print("(Dry run - no files written)")
    
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())