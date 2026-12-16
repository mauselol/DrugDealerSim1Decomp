#!/usr/bin/env python3
"""Probe-parse UE4 pak v7 index (plaintext here): mount, count, entries.
Empirically validates FPakEntry layout against entry #2/#3 filename sanity.
Read-only. Usage: 06-pak-index-probe.py <pak> [indexOffset] [indexSize]
"""
import struct, sys
from pathlib import Path

p = Path(sys.argv[1])
INDEX_OFF = int(sys.argv[2]) if len(sys.argv) > 2 else 11300746533
INDEX_SZ = int(sys.argv[3]) if len(sys.argv) > 3 else 10289661

with open(p, "rb") as f:
    f.seek(INDEX_OFF)
    idx = f.read(INDEX_SZ)

pos = 0
def rd(fmt):
    global pos
    n = struct.calcsize(fmt)
    v = struct.unpack_from(fmt, idx, pos); pos += n
    return v[0] if len(v) == 1 else v

def rd_string():
    global pos
    n, = struct.unpack_from("<i", idx, pos); pos += 4
    raw = idx[pos:pos + n]; pos += n
    return raw.rstrip(b"\x00").decode("utf-8", "replace")

mount = rd_string()
count, = struct.unpack_from("<i", idx, pos); pos += 4
print(f"mount={mount!r} fileCount={count}")

def rd_entry():
    global pos
    offset, size, unc, comp = struct.unpack_from("<QQQI", idx, pos); pos += 8*3 + 4
    hsh = idx[pos:pos+20]; pos += 20
    # v7 disk index layout (empirically decoded): blocks BEFORE flags/blockSize
    blocks = []
    if comp != 0:
        nb, = struct.unpack_from("<i", idx, pos); pos += 4
        for _ in range(nb):
            cs, ce = struct.unpack_from("<QQ", idx, pos); pos += 16
            blocks.append((cs, ce))
    flags = idx[pos]; pos += 1
    cbs, = struct.unpack_from("<I", idx, pos); pos += 4
    return dict(offset=offset, size=size, unc=unc, comp=comp, hash=hsh.hex(), flags=flags, blocks=blocks, blockSize=cbs)

ok = True
for i in range(5):
    name = rd_string()
    e = rd_entry()
    print(f"[{i}] {name}")
    print(f"     off={e['offset']} size={e['size']} unc={e['unc']} comp={e['comp']} flags={e['flags']} blocks={len(e['blocks'])} blockSize={e['blockSize']}")
    plausible = (0 <= e['offset'] < p.stat().st_size and 0 < e['size'] <= 200_000_000
                 and e['comp'] in (0, 1, 2, 3) and 0 < e['unc'] <= 500_000_000)
    print("     plausible:", plausible)
    ok &= plausible
print("LAYOUT OK" if ok else "LAYOUT MISMATCH - inspect raw bytes")
