#!/usr/bin/env python3
"""Read-only UTF-16LE string scan of the shipping exe (LLVM strings is ASCII-only here).
Looks for engine version, plugin names (e.g. Rama), save-system and DDS class hints.
Usage: python 04-scan-strings.py <Shipping.exe> [out.txt]
"""
import re, sys
from pathlib import Path

exe = Path(sys.argv[1]); out = Path(sys.argv[2]) if len(sys.argv) > 2 else None
data = exe.read_bytes()
# UTF-16LE printable runs
pat = re.compile(rb"(?:[ -~]\x00){4,}")
hits = []
interesting = re.compile(r"(^\d+\.\d+|UE4|UE5|Release|Engine|Changelist|Rama|SaveGame|DrugDealer|Blueprint|PakFile|AES|Oodle|Zlib|PhysX|Steamworks)", re.I)
seen = set()
for m in pat.finditer(data):
    try: s = m.group().decode("utf-16le")
    except Exception: continue
    if s in seen: continue
    seen.add(s)
    if interesting.search(s):
        hits.append(s)
text = "\n".join(hits)
print(f"unique utf16 hits: {len(hits)}")
for s in hits[:120]: print(" ", s[:200])
if out:
    out.write_text(text, encoding="utf-8")
    print(f"wrote {out}")
