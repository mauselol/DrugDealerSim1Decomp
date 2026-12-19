#!/usr/bin/env python3
"""
Extract .text$mn (or other .text*) section from a COFF .obj file.
Usage: extract_text_section.py <input.obj> <output.bin> [section_name]
If section_name not provided, tries .text$mn, then .text, then first .text*.
Returns 0 on success, 1 on failure.
"""
import struct
import sys
from pathlib import Path

def extract_text_section(obj_path: Path, out_path: Path, section_name: str = None) -> bool:
    data = obj_path.read_bytes()
    if len(data) < 20:
        print(f"ERROR: {obj_path}: too small for COFF header", file=sys.stderr)
        return False

    # COFF header
    machine, nsec, _td, _symptr, _nsym, optsz, _ch = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x8664:
        print(f"ERROR: {obj_path}: not AMD64 (machine=0x{machine:04x})", file=sys.stderr)
        return False

    # Section headers start at offset 20 + optsz
    sec_off = 20 + optsz
    sections = []
    for i in range(nsec):
        h = sec_off + i * 40
        if h + 40 > len(data):
            print(f"ERROR: section header {i} out of bounds", file=sys.stderr)
            return False
        name = data[h:h+8].rstrip(b'\x00').decode(errors='replace')
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", data, h + 8)
        sections.append((name, vsize, vaddr, rsize, raddr))

    # Find target section
    target = None
    if section_name:
        for sec in sections:
            if sec[0] == section_name:
                target = sec
                break
    else:
        # Priority: .text$mn > .text > first .text*
        for name in (".text$mn", ".text"):
            for sec in sections:
                if sec[0] == name:
                    target = sec
                    break
            if target:
                break
        if not target:
            for sec in sections:
                if sec[0].startswith(".text"):
                    target = sec
                    break

    if not target:
        print(f"ERROR: no .text* section found in {obj_path}", file=sys.stderr)
        print(f"Available sections: {[s[0] for s in sections]}", file=sys.stderr)
        return False

    name, vsize, vaddr, rsize, raddr = target
    if rsize == 0:
        print(f"ERROR: section {name} has no raw data", file=sys.stderr)
        return False

    out_path.write_bytes(data[raddr:raddr+rsize])
    print(f"extracted {name} ({rsize} bytes) -> {out_path}")
    return True


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    obj = Path(sys.argv[1])
    out = Path(sys.argv[2])
    section = sys.argv[3] if len(sys.argv) > 3 else None
    if not obj.exists():
        print(f"ERROR: {obj} not found", file=sys.stderr)
        return 1
    ok = extract_text_section(obj, out, section)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())