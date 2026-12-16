#!/usr/bin/env python3
"""Read-only parse of a UE4 .pak footer (last bytes). Usage: 05-pak-footer.py <pak>"""
import struct, sys
from pathlib import Path

PAK_MAGIC = 0x5A6F12E1
p = Path(sys.argv[1]); size = p.stat().st_size
with open(p, "rb") as f:
    f.seek(max(0, size - 512))
    tail = f.read()
magic_le = struct.pack("<I", PAK_MAGIC)
idx = tail.rfind(magic_le)
print(f"pak size: {size}")
if idx < 0:
    print("magic 0x5A6F12E1 not found in last 512 bytes (encrypted/obfuscated footer?)")
    print("last 64 bytes hex:", tail[-64:].hex())
    sys.exit(0)
print(f"magic at tail offset {idx} (bytes from EOF: {len(tail)-idx})")
after = tail[idx + 4:]
print("bytes after magic (first 32):", after[:32].hex())
if len(after) >= 4:
    ver, = struct.unpack("<I", after[:4])
    print(f"u32 after magic: {ver} (0x{ver:x})  [pak version field in >=v7 layout is AFTER this; read as candidate]")
# UE4 pak footer layout (v7+): [EncryptionKeyGuid 16B][bEncryptedIndex 1B][Magic 4B][Version 4B][IndexOffset 8B][IndexSize 8B][IndexHash 20B]
if idx >= 17:
    guid = tail[idx - 16:idx]; enc = tail[idx - 1]
    print(f"candidate guid (16B before magic): {guid.hex()}")
    print(f"candidate encryptedIndex byte: {enc}")
if len(after) >= 4 + 8 + 8 + 20:
    ver, = struct.unpack("<I", after[:4])
    off, sz = struct.unpack("<QQ", after[4:20])
    print(f"candidate version={ver} indexOffset={off} indexSize={sz}")
    print(f"candidate indexHash(20B): {after[20:40].hex()}")
    print(f"indexEnd={off+sz} pakSize={size} diff={size-(off+sz)}")
