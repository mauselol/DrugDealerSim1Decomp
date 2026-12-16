#!/usr/bin/env python3
"""Extract EXACT pak paths listed in a file (one per line). Read-only on the pak.
Usage: 18-extract-by-list.py <pak> <outdir> <pathlist-file>
Reuses the same v7 index parser as 08-extract-pak-files.py.
"""
import struct, sys, zlib
from pathlib import Path

p = Path(sys.argv[1]); outdir = Path(sys.argv[2]); wanted = set()
for ln in open(sys.argv[3], encoding="utf-8"):
    ln = ln.strip()
    if ln:
        wanted.add(ln)
size = p.stat().st_size
with open(p, "rb") as f:
    f.seek(size - 61); footer = f.read(61)
magic, ver = struct.unpack_from("<II", footer, 17)
index_off, index_sz = struct.unpack_from("<QQ", footer, 25)
assert magic == 0x5A6F12E1 and ver == 7
with open(p, "rb") as f:
    f.seek(index_off); idx = f.read(index_sz)
pos = 0
def rd_string():
    global pos
    n, = struct.unpack_from("<i", idx, pos); pos += 4
    raw = idx[pos:pos + n]; pos += n
    return raw.rstrip(b"\x00").decode("utf-8", "replace")
_ = rd_string()
count, = struct.unpack_from("<i", idx, pos); pos += 4
entries = {}
for _i in range(count):
    name = rd_string()
    off, sz, unc, comp = struct.unpack_from("<QQQI", idx, pos); pos += 28
    pos += 20
    blocks = []
    if comp != 0:
        nb, = struct.unpack_from("<i", idx, pos); pos += 4
        for _b in range(nb):
            cs, ce = struct.unpack_from("<QQ", idx, pos); pos += 16
            blocks.append((cs, ce))
    flags = idx[pos]; pos += 1
    cbs, = struct.unpack_from("<I", idx, pos); pos += 4
    if name in wanted:
        entries[name] = dict(offset=off, size=sz, unc=unc, comp=comp, blocks=blocks)
missing = wanted - set(entries)
print(f"requested {len(wanted)}, found {len(entries)}, missing {len(missing)}")
with open(p, "rb") as f:
    for name, e in entries.items():
        if e["comp"] == 1:
            buf = b""
            for cs, ce in e["blocks"]:
                f.seek(e["offset"] + cs); buf += zlib.decompress(f.read(ce - cs))
        elif e["comp"] == 0:
            f.seek(e["offset"] + 53); buf = f.read(e["unc"])
        else:
            raise SystemExit(f"unsupported compression {e['comp']} for {name}")
        dst = outdir / name
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(buf)
for m in sorted(missing)[:20]:
    print("missing:", m)
print("done")
