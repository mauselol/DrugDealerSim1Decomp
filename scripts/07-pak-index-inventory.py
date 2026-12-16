#!/usr/bin/env python3
"""Parse the full (plaintext) UE4.21 pak v7 index. Read-only.
Writes CSV (all entries) + summary JSON. Usage: 07-pak-index-inventory.py <pak> <outdir>
"""
import csv, json, struct, sys
from collections import Counter
from pathlib import Path

p = Path(sys.argv[1]); outdir = Path(sys.argv[2])
data = p.read_bytes()[-1024 * 1024:]  # not used; index read via seeks below
size = p.stat().st_size
with open(p, "rb") as f:
    f.seek(size - 61)
    footer = f.read(61)
guid = footer[:16].hex(); enc_index = footer[16]
magic, ver = struct.unpack_from("<II", footer, 17)
index_off, index_sz = struct.unpack_from("<QQ", footer, 25)
print(f"version={ver} indexOff={index_off} indexSize={index_sz} guid={guid} encIndex={enc_index}")
with open(p, "rb") as f:
    f.seek(index_off); idx = f.read(index_sz)

pos = 0
def rd_string():
    global pos
    n, = struct.unpack_from("<i", idx, pos); pos += 4
    raw = idx[pos:pos + n]; pos += n
    return raw.rstrip(b"\x00").decode("utf-8", "replace")

mount = rd_string()
count, = struct.unpack_from("<i", idx, pos); pos += 4
rows = []
for i in range(count):
    name = rd_string()
    off, sz, unc, comp = struct.unpack_from("<QQQI", idx, pos); pos += 28
    hsh = idx[pos:pos + 20].hex(); pos += 20
    blocks = []
    if comp != 0:
        nb, = struct.unpack_from("<i", idx, pos); pos += 4
        for _ in range(nb):
            cs, ce = struct.unpack_from("<QQ", idx, pos); pos += 16
            blocks.append((cs, ce))
    flags = idx[pos]; pos += 1
    cbs, = struct.unpack_from("<I", idx, pos); pos += 4
    rows.append(dict(index=i, path=name, offset=off, size=sz, uncompressed=unc,
                     compression=comp, flags=flags, blockSize=cbs, sha1=hsh,
                     blocks=len(blocks)))
print(f"parsed {len(rows)} entries, consumed {pos}/{len(idx)} index bytes")
ext = Counter(Path(r["path"]).suffix.lower() or "(none)" for r in rows)
compc = Counter(r["compression"] for r in rows)
flagc = Counter(r["flags"] for r in rows)
def under(prefix, depth=3):
    c = Counter()
    for r in rows:
        if r["path"].startswith(prefix):
            rest = r["path"][len(prefix):].split("/")
            c["/".join(rest[:depth])] += 1
    return c
summary = dict(
    pak=str(p), pakBytes=size, version=ver, mount=mount, fileCount=count,
    parsed=len(rows), indexBytesConsumed=pos, indexSize=index_sz,
    indexOffset=index_off, guid=guid, encryptedIndex=enc_index,
    extensions=dict(ext.most_common()),
    compressionMethods={str(k): v for k, v in compc.items()},
    flags={str(k): v for k, v in flagc.items()},
    totalCompressed=sum(r["size"] for r in rows),
    totalUncompressed=sum(r["uncompressed"] for r in rows),
    topGameFolders=dict(under("DrugDealerSimulator/Content/", 2).most_common(40)),
    topEngineFolders=dict(under("Engine/Content/", 2).most_common(20)),
    encryptedFiles=sum(1 for r in rows if r["flags"] & 1),
)
outdir.mkdir(parents=True, exist_ok=True)
with open(outdir / "pak-index.csv", "w", newline="", encoding="utf-8") as fh:
    w = csv.DictWriter(fh, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
(outdir / "pak-index-summary.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
print(json.dumps({k: summary[k] for k in
      ["fileCount", "extensions", "compressionMethods", "flags", "encryptedFiles",
       "totalUncompressed"]}, indent=2))
print("top game folders:", dict(list(summary["topGameFolders"].items())[:15]))
print(f"wrote {outdir/'pak-index.csv'} and pak-index-summary.json")
