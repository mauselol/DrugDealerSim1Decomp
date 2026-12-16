#!/usr/bin/env python3
"""Extract raw function bytes from a PE by RVA/VA+size (for differential testing).
Read-only on the exe copy. Usage:
  12-extract-func-bytes.py <exe> <VA> <size> [out.bin]
Section data is mapped by RVA so the bytes equal what Ghidra shows.
"""
import struct, sys
from pathlib import Path

exe, va, size = Path(sys.argv[1]), int(sys.argv[2], 0), int(sys.argv[3], 0)
data = exe.read_bytes()
pe = struct.unpack_from("<I", data, 0x3c)[0]
nsec = struct.unpack_from("<H", data, pe + 6)[0]
optsz = struct.unpack_from("<H", data, pe + 20)[0]
imagebase = struct.unpack_from("<Q", data, pe + 24 + 24)[0]
rva = va - imagebase
soff = pe + 24 + optsz
sections = []
for i in range(nsec):
    o = soff + i * 40
    name = data[o:o+8].rstrip(b"\x00").decode(errors="replace")
    vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", data, o + 8)
    sections.append((name, vaddr, vsize, raddr, rsize))

def file_off(r):
    for name, vaddr, vsize, raddr, rsize in sections:
        if vaddr <= r < vaddr + max(vsize, rsize):
            delta = r - vaddr
            if delta < rsize:
                return raddr + delta, name
            raise SystemExit(f"RVA 0x{r:x} in section {name} beyond raw data (uninitialized)")
    raise SystemExit(f"RVA 0x{r:x} not in any section")

off, sec = file_off(rva)
buf = data[off:off+size]
print(f"VA 0x{va:x} -> RVA 0x{rva:x} -> file 0x{off:x} [{sec}] {len(buf)} bytes")
print("head:", buf[:32].hex())
if len(sys.argv) > 4:
    Path(sys.argv[4]).write_bytes(buf)
    print(f"wrote {sys.argv[4]}")
