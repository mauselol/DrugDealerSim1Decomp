#!/usr/bin/env python3
"""Extract selected files from the plaintext UE4.21 pak v7 (read-only on the pak).
Parses the index, zlib-decompresses blocks (or copies stored data), verifies
uncompressed sizes, writes files mirroring their pak paths under the outdir.
Usage: 08-extract-pak-files.py <pak> <outdir> <substring> [more substrings...]
Example: 08-extract-pak-files.py game.pak C:\\dds-root\\dds-decomp\\extracted DataTables/DrugDatabase DataTables/NewDrugData
NOT run yet (prepared only, per owner: install everything, start nothing).
"""
import struct, sys, zlib
from pathlib import Path

p = Path(sys.argv[1]); outdir = Path(sys.argv[2]); pats = sys.argv[3:]
size = p.stat().st_size
with open(p, "rb") as f:
    f.seek(size - 61); footer = f.read(61)
magic, ver = struct.unpack_from("<II", footer, 17)
index_off, index_sz = struct.unpack_from("<QQ", footer, 25)
assert magic == 0x5A6F12E1 and ver == 7, f"unexpected pak magic/version {magic:#x}/{ver}"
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
    pos += 20  # sha1
    blocks = []
    if comp != 0:
        nb, = struct.unpack_from("<i", idx, pos); pos += 4
        for _b in range(nb):
            cs, ce = struct.unpack_from("<QQ", idx, pos); pos += 16
            blocks.append((cs, ce))
    flags = idx[pos]; pos += 1
    cbs, = struct.unpack_from("<I", idx, pos); pos += 4
    entries[name] = dict(offset=off, size=sz, unc=unc, comp=comp, blocks=blocks, flags=flags, blockSize=cbs)

print(f"parsed entries: {len(entries)}; keys containing 'NewDrug': {[k for k in entries if 'NewDrug' in k][:6]}")
wanted = [n for n in entries if any(pat in n for pat in pats)]
print(f"matched {len(wanted)} files:")
for n in wanted:
    e = entries[n]
    print(f"  {n} off={e['offset']} size={e['size']} unc={e['unc']} comp={e['comp']} blocks={e['blocks'][:2]}")
with open(p, "rb") as f:
    for name in wanted:
        e = entries[name]
        if e["comp"] == 1:  # zlib, absolute block ranges in index
            buf = b""
            for cs, ce in e["blocks"]:
                # index block ranges are RELATIVE to the entry offset (UE4.21 absolutizes on load)
                f.seek(e["offset"] + cs); buf += zlib.decompress(f.read(ce - cs))
        elif e["comp"] == 0:  # stored: skip in-data FPakEntry header (53 bytes for v7 stored)
            f.seek(e["offset"] + 53); buf = f.read(e["unc"])
        else:
            raise SystemExit(f"unsupported compression {e['comp']} for {name}")
        status = "OK" if len(buf) == e["unc"] else f"SIZE MISMATCH got {len(buf)} want {e['unc']}"
        dst = outdir / name
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(buf)
        print(f"{status} {name} ({len(buf)} bytes) -> {dst}")
print("done")
