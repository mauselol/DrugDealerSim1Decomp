#!/usr/bin/env python3
"""Probe a cooked .uasset: magic, first header u32s, readable name strings.
Read-only. Usage: 09-uasset-probe.py <file.uasset> [max_strings]
"""
import re, struct, sys
from pathlib import Path

p = Path(sys.argv[1]); data = p.read_bytes()
print(f"{p.name}: {len(data)} bytes")
magic, = struct.unpack_from("<I", data, 0)
print(f"magic: 0x{magic:08x} {'OK (.uasset)' if magic == 0x9E2A83C1 else 'UNEXPECTED'}")
print("first u32s:", [struct.unpack_from('<i', data, o)[0] for o in range(4, 60, 4)])
names = re.findall(rb"[ -~]{4,}", data)
seen = []
for n in names:
    s = n.decode()
    if s not in seen: seen.append(s)
print(f"ascii strings: {len(seen)} (first 60):")
for s in seen[:60]: print(" ", s[:160])
