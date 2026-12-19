#!/usr/bin/env python3
"""Emulate ONE function of the original image with Unicorn (semantic oracle).
Maps the real PE sections at their image VAs (so rip-relative/global refs resolve
exactly as shipped), sets up args, runs N deterministic cases, prints JSON per case.

Usage: 13-emulate-func.py <exe> <addr> [cases] [--bufsize 0x800]
Case scheme (identical in C++ harnesses):
  RCX = buffer VA (0x200000000), RDX = R8 = R9 = case * 0x1111
  buffer[i] = (i*131 + case*17) & 0xFF
Output: {"case": n, "rax": .., "err": .., "writes": [[off, byte], ...]}
"""
import json, struct, sys
from unicodedata import normalize

from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UcError
from unicorn.x86_const import (UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8,
                              UC_X86_REG_R9, UC_X86_REG_RAX, UC_X86_REG_RSP,
                              UC_X86_REG_RIP, UC_X86_REG_XMM0)

IMG = 0x140000000
BUF = 0x200000000
STACK = 0x300000000
STACK_SIZE = 0x10000
SENTINEL = 0x0F000F00  # emulation stops here (jumped to by the capture stub)
SENT_PAGE = 0xDEADB000
BUF_SIZE = 0x1000
STUB = 0x0F000000      # trampoline: movsd [XMMOUT], xmm0 ; jmp SENTINEL
XMMOUT = 0x10000000    # < 4 GiB so the absolute disp32 addressing works

def map_image(uc, data):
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

def run_case(exe, addr, case, bufsize, seed_args=False):
    data = open(exe, "rb").read()
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    base = map_image(uc, data)
    buf_span = (bufsize + 0xFFF) & ~0xFFF
    uc.mem_map(BUF, max(buf_span, 0x1000))
    uc.mem_map(STACK, STACK_SIZE)
    uc.mem_map(STUB, 0x1000)
    uc.mem_map(XMMOUT, 0x1000)
    # capture xmm0 then jump to SENTINEL (emu_start stops there). A jump - not a
    # ret - so functions that store to [rsp+8] cannot clobber our control flow.
    rel = SENTINEL - (STUB + 14)  # E9 rel32 is relative to the end of the jmp
    stub_code = (b"\xf2\x0f\x11\x04\x25" + struct.pack("<I", XMMOUT)
                 + b"\xe9" + struct.pack("<i", rel))
    uc.mem_write(STUB, stub_code)
    rsp = STACK + STACK_SIZE // 2
    # function's `ret` lands in the XMM0 capture stub
    uc.mem_write(rsp, struct.pack("<Q", STUB))
    if seed_args:
        # every qword points back into the mapped buffer -> safe deref chains
        buf = b"".join(struct.pack("<Q", BUF + ((i * 8) % 0x800))
                       for i in range(bufsize // 8))
    else:
        buf = bytes(((i * 131 + case * 17) & 0xFF) for i in range(bufsize))
    uc.mem_write(BUF, buf)
    args = ((UC_X86_REG_RSP, rsp), (UC_X86_REG_RCX, BUF),
            (UC_X86_REG_RDX, case * 0x1111), (UC_X86_REG_R8, case * 0x1111),
            (UC_X86_REG_R9, case * 0x1111))
    if seed_args:
        # map a scratch arg page whose first qwords point back at BUF so thunks
        # that dereference [rdx]/[r8]/[r9] get a readable "object" pointer
        ARGS = 0x210000000
        uc.mem_map(ARGS, 0x1000)
        uc.mem_write(ARGS, struct.pack("<QQQQ", BUF, BUF, BUF, BUF))
        args = ((UC_X86_REG_RSP, rsp), (UC_X86_REG_RCX, BUF),
                (UC_X86_REG_RDX, ARGS), (UC_X86_REG_R8, ARGS + 0x100),
                (UC_X86_REG_R9, ARGS + 0x200))
        uc.mem_write(ARGS + 0x100, struct.pack("<QQ", BUF, BUF))
        uc.mem_write(ARGS + 0x200, struct.pack("<QQ", BUF, BUF))
    for reg, val in args:
        uc.reg_write(reg, val)
    out = {"case": case}
    try:
        uc.emu_start(addr, SENTINEL, count=10000)
        rax = uc.reg_read(UC_X86_REG_RAX)
        out["rax"] = rax
        # XMM0 captured by the stub on return: low 64 bits (float in low 32 / double in 64)
        out["xmm0"] = struct.unpack("<Q", bytes(uc.mem_read(XMMOUT, 8)))[0].to_bytes(8, "little").hex()
        after = uc.mem_read(BUF, bufsize)
        out["writes"] = [[i, b] for i, b in enumerate(after) if b != buf[i]][:64]
        # dump what rax points at (content oracle for pointer/string returners)
        if rax and rax < (1 << 40):
            try:
                out["at_rax"] = bytes(uc.mem_read(rax, 64)).hex()
            except UcError:
                out["at_rax"] = "unmapped"
    except UcError as e:
        out["err"] = str(e)
        out["rip"] = uc.reg_read(UC_X86_REG_RIP)
    return out

def main(argv):
    if len(argv) < 2:
        print(__doc__); return 2
    exe, addr = argv[0], int(argv[1], 0)
    cases = int(argv[2]) if len(argv) > 2 and argv[2].isdigit() else 5
    bufsize = 0x800
    if "--bufsize" in argv:
        bufsize = int(argv[argv.index("--bufsize") + 1], 0)
    seed_args = "--seed-args" in argv
    for n in range(cases):
        print(json.dumps(run_case(exe, addr, n, bufsize, seed_args)))
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
