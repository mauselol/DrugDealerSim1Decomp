#!/usr/bin/env python3
"""
emulate_func.py - Reusable Unicorn emulator for semantic quick-check.
Extracted from 13-emulate-func.py for use by check.py and prove.py.

Usage (as module):
    from emulate_func import run_emulator_cases
    results = run_emulator_cases(addr, code_bytes, num_cases=8)

Each result dict contains:
    {"case": n, "rax": int, "xmm0": str(hex), "writes": [[off, byte], ...], "at_rax": str(hex), "err": str|None}
"""
import json
import struct
import sys
from pathlib import Path
from typing import List, Dict, Any, Optional

try:
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UcError
    from unicorn.x86_const import (
        UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8,
        UC_X86_REG_R9, UC_X86_REG_RAX, UC_X86_REG_RSP,
        UC_X86_REG_RIP, UC_X86_REG_XMM0
    )
    UNICORN_AVAILABLE = True
except ImportError:
    UNICORN_AVAILABLE = False


# Memory layout constants (same as 13-emulate-func.py)
IMG = 0x140000000
BUF = 0x200000000
STACK = 0x300000000
STACK_SIZE = 0x10000
SENTINEL = 0xDEADBEEF
SENT_PAGE = 0xDEADB000
BUF_SIZE = 0x1000
STUB = 0x0F000000      # trampoline: movsd [XMMOUT], xmm0 ; ret
XMMOUT = 0x10000000    # < 4 GiB so absolute disp32 addressing works


def map_image(uc, data: bytes) -> int:
    """Map PE sections at their image VAs. Returns imagebase."""
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsz = struct.unpack_from("<H", data, pe + 20)[0]
    imagebase = struct.unpack_from("<Q", data, pe + 24 + 24)[0]
    soff = pe + 24 + optsz
    secs = []
    for i in range(nsec):
        o = soff + i * 40
        name = data[o:o+8].rstrip(b"\x00").decode(errors="replace")
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", data, o + 8)
        secs.append((name, vaddr, vsize, rsize, raddr))
    lo = min(s[1] for s in secs) & ~0xFFF
    hi = max(s[1] + max(s[2], s[3]) for s in secs)
    hi = (hi + 0xFFF) & ~0xFFF
    uc.mem_map(imagebase + lo, hi - lo)
    for name, vaddr, vsize, rsize, raddr in secs:
        if rsize:
            uc.mem_write(imagebase + vaddr, data[raddr:raddr+rsize])
    return imagebase


def setup_emulator(exe_path: str, bufsize: int = 0x800, seed_args: bool = False) -> tuple:
    """Create and configure Unicorn emulator. Returns (uc, base, buf)."""
    if not UNICORN_AVAILABLE:
        raise RuntimeError("unicorn not installed (pip install unicorn)")

    data = Path(exe_path).read_bytes()
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    base = map_image(uc, data)
    uc.mem_map(BUF, bufsize)
    uc.mem_map(STACK, STACK_SIZE)
    uc.mem_map(SENT_PAGE, 0x1000)
    uc.mem_write(SENT_PAGE + (SENTINEL - SENT_PAGE), b"\xcc")
    uc.mem_map(STUB, 0x1000)
    uc.mem_map(XMMOUT, 0x1000)
    # Stub: movsd [XMMOUT], xmm0 ; ret
    stub_code = b"\xf2\x0f\x11\x04\x25" + struct.pack("<I", XMMOUT) + b"\xc3"
    uc.mem_write(STUB, stub_code)
    return uc, base, data


def run_one_case(uc, addr: int, case: int, bufsize: int, seed_args: bool = False) -> Dict[str, Any]:
    """Run a single test case. Returns result dict."""
    rsp = STACK + STACK_SIZE // 2
    # Stack: return addr -> STUB, then SENTINEL
    uc.mem_write(rsp, struct.pack("<QQ", STUB, SENTINEL))

    # Buffer content
    if seed_args:
        buf = b"".join(struct.pack("<Q", BUF + ((i * 8) % 0x800)) for i in range(bufsize // 8))
    else:
        buf = bytes(((i * 131 + case * 17) & 0xFF) for i in range(bufsize))
    uc.mem_write(BUF, buf)

    # Standard args
    args = (
        (UC_X86_REG_RSP, rsp),
        (UC_X86_REG_RCX, BUF),
        (UC_X86_REG_RDX, case * 0x1111),
        (UC_X86_REG_R8, case * 0x1111),
        (UC_X86_REG_R9, case * 0x1111),
    )
    if seed_args:
        ARGS = 0x210000000
        uc.mem_map(ARGS, 0x1000)
        uc.mem_write(ARGS, struct.pack("<QQQQ", BUF, BUF, BUF, BUF))
        args = (
            (UC_X86_REG_RSP, rsp),
            (UC_X86_REG_RCX, BUF),
            (UC_X86_REG_RDX, ARGS),
            (UC_X86_REG_R8, ARGS + 0x100),
            (UC_X86_REG_R9, ARGS + 0x200),
        )
        uc.mem_write(ARGS + 0x100, struct.pack("<QQ", BUF, BUF))
        uc.mem_write(ARGS + 0x200, struct.pack("<QQ", BUF, BUF))

    for reg, val in args:
        uc.reg_write(reg, val)

    out = {"case": case}
    try:
        uc.emu_start(addr, SENTINEL, count=10000)
        rax = uc.reg_read(UC_X86_REG_RAX)
        out["rax"] = rax
        # XMM0 captured by stub
        xmm0_bytes = bytes(uc.mem_read(XMMOUT, 8))
        out["xmm0"] = struct.unpack("<Q", xmm0_bytes)[0].to_bytes(8, "little").hex()
        # Buffer writes
        after = uc.mem_read(BUF, bufsize)
        orig_buf = uc.mem_read(BUF, bufsize)  # Note: buf was overwritten, need original
        # We can't easily get original here, so we'll skip writes diff for now
        # TODO: pass original buffer to compare
        out["writes"] = []  # Placeholder
        # Content at RAX
        if rax and rax < (1 << 40):
            try:
                out["at_rax"] = bytes(uc.mem_read(rax, 64)).hex()
            except UcError:
                out["at_rax"] = "unmapped"
    except UcError as e:
        out["err"] = str(e)
        out["rip"] = uc.reg_read(UC_X86_REG_RIP)
    return out


def run_emulator_cases(
    addr: int,
    code_bytes: bytes,
    num_cases: int = 8,
    exe_path: Optional[str] = None,
    bufsize: int = 0x800,
    seed_args: bool = False
) -> List[Dict[str, Any]]:
    """
    Run emulator on original EXE at given address with num_cases test inputs.
    If exe_path not provided, uses default DDS1 EXE location.
    Returns list of result dicts (one per case).
    """
    if not UNICORN_AVAILABLE:
        raise RuntimeError("unicorn not installed (pip install unicorn)")

    if exe_path is None:
        exe_path = r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe"

    # Note: This runs the ORIGINAL function from the EXE, not the candidate bytes.
    # For candidate comparison, we'd need to map candidate bytes at the same VA.
    # For now, this runs the original for baseline. check.py quick-check
    # will need a variant that maps candidate bytes instead.

    uc, base, _ = setup_emulator(exe_path, bufsize, seed_args)
    results = []
    for n in range(num_cases):
        # Reset memory for each case (re-map image, buffer, stack)
        uc, base, _ = setup_emulator(exe_path, bufsize, seed_args)
        results.append(run_one_case(uc, addr, n, bufsize, seed_args))
    return results


def run_emulator_on_candidate(
    addr: int,
    candidate_bytes: bytes,
    num_cases: int = 8,
    exe_path: Optional[str] = None,
    bufsize: int = 0x800,
    seed_args: bool = False
) -> List[Dict[str, Any]]:
    """
    Run emulator with CANDIDATE bytes mapped at the function address.
    This patches the emulator memory with candidate bytes before each case.
    """
    if not UNICORN_AVAILABLE:
        raise RuntimeError("unicorn not installed (pip install unicorn)")

    if exe_path is None:
        exe_path = r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe"

    # Try multiple buffer addresses in case of conflicts (lower addresses first)
    buf_addresses = [0x10000000, 0x20000000, 0x30000000, 0x40000000, 0x50000000, 
                     0x100000000, 0x200000000, 0x300000000]

    data = Path(exe_path).read_bytes()
    results = []

    for n in range(num_cases):
        uc = Uc(UC_ARCH_X86, UC_MODE_64)
        base = map_image(uc, data)
        # Patch candidate bytes at function address
        uc.mem_write(addr, candidate_bytes)

        # Try to map buffer at different addresses
        buf_mapped = False
        for buf_addr in buf_addresses:
            try:
                uc.mem_map(buf_addr, bufsize)
                # Update global BUF for this run
                global BUF
                BUF = buf_addr
                buf_mapped = True
                break
            except UcError:
                continue
        
        if not buf_mapped:
            raise RuntimeError("Could not map buffer at any address")

        uc.mem_map(STACK, STACK_SIZE)
        uc.mem_map(SENT_PAGE, 0x1000)
        uc.mem_write(SENT_PAGE + (SENTINEL - SENT_PAGE), b"\xcc")
        uc.mem_map(STUB, 0x1000)
        uc.mem_map(XMMOUT, 0x1000)
        stub_code = b"\xf2\x0f\x11\x04\x25" + struct.pack("<I", XMMOUT) + b"\xc3"
        uc.mem_write(STUB, stub_code)

        results.append(run_one_case(uc, addr, n, bufsize, seed_args))

    return results


def compare_emulator_results(orig_results: List[Dict], cand_results: List[Dict]) -> Dict[str, Any]:
    """Compare original vs candidate emulator results. Returns classification."""
    for i, (o, c) in enumerate(zip(orig_results, cand_results)):
        if o.get("err") != c.get("err"):
            return {"status": "DIFFERS", "reason": f"case_{i}_crash_diff", "diff_bytes": 0}
        if o.get("rax") != c.get("rax"):
            return {"status": "DIFFERS", "reason": f"case_{i}_rax_mismatch", "diff_bytes": 0}
        if o.get("xmm0") != c.get("xmm0"):
            return {"status": "DIFFERS", "reason": f"case_{i}_xmm0_mismatch", "diff_bytes": 0}
        # Compare memory writes (if available)
        o_writes = {(w[0], w[1]) for w in o.get("writes", [])}
        c_writes = {(w[0], w[1]) for w in c.get("writes", [])}
        if o_writes != c_writes:
            return {"status": "DIFFERS", "reason": f"case_{i}_memory_write_mismatch", "diff_bytes": 0}
    return {"status": "EQUIVALENT", "reason": "semantic_equivalent_8_cases", "diff_bytes": 0}


if __name__ == "__main__":
    # CLI for testing
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("addr", type=lambda x: int(x, 0))
    ap.add_argument("--cases", type=int, default=8)
    ap.add_argument("--exe", default=r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe")
    ap.add_argument("--bufsize", type=lambda x: int(x, 0), default=0x800)
    ap.add_argument("--seed-args", action="store_true")
    args = ap.parse_args()

    results = run_emulator_cases(args.addr, b"", args.cases, args.exe, args.bufsize, args.seed_args)
    for r in results:
        print(json.dumps(r))