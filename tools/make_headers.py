#!/usr/bin/env python3
"""Maintainers only: turn a UE4SS C++ header dump of the game into src/include/types/*.h

  python tools/make_headers.py "path to CXXHeaderDump/DrugDealerSimulator.hpp"

Existing files are never overwritten. Fields keep their real names and offsets. Methods are not generated, because the dump does not know
their return types: people add those by hand in src/include/methods/<Class>.h (never overwritten).
"""
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INC = ROOT / "src" / "include"
BASIC = {"int32": 4, "uint32": 4, "float": 4, "bool": 1, "uint8": 1, "int8": 1, "int64": 8, "uint64": 8,
         "double": 8, "int16": 2, "uint16": 2}
CORE = """#pragma once
// The few Unreal types the generated headers need.
#define offsetof(type, field) __builtin_offsetof(type, field)

typedef signed char int8;
typedef unsigned char uint8;
typedef short int16;
typedef unsigned short uint16;
typedef int int32;
typedef unsigned int uint32;
typedef long long int64;
typedef unsigned long long uint64;

template <class T> struct TArray {
    T* Data;
    int32 Num;
    int32 Max;
};

template <class T> struct TSubclassOf {
    class UClass* Class;
};

struct FName {
    int32 Index;
    int32 Number;
};

struct FString {
    TArray<wchar_t> Text;
};

struct FVector {
    float X, Y, Z;
};

struct FRotator {
    float Pitch, Yaw, Roll;
};

struct FLinearColor {
    float R, G, B, A;
};
"""
KNOWN = {"FName": 8, "FString": 16, "FVector": 12, "FRotator": 12, "FLinearColor": 16}


def declare(typ, name, size, structs, need):
    """C++ for one field, or raw bytes of the right size when the type is not known here."""
    typ = typ.strip()
    if typ in BASIC and BASIC[typ] == size or typ in KNOWN and KNOWN[typ] == size:
        return f"{typ} {name};"
    m = re.fullmatch(r"class (\w+)\*", typ)
    if m and size == 8:
        return f"class {m[1]}* {name};"
    m = re.fullmatch(r"TSubclassOf<class (\w+)>", typ)
    if m and size == 8:
        return f"TSubclassOf<class {m[1]}> {name};"
    m = re.fullmatch(r"TArray<(?:class )?(\w+)(\*?)>", typ)
    if m and size == 16:
        inner = m[1]
        if m[2]:
            return f"TArray<class {inner}*> {name};"
        if inner in BASIC or inner in KNOWN:
            return f"TArray<{inner}> {name};"
        if inner in structs:
            need.add(inner)
            return f"TArray<{inner}> {name};"
    if typ in structs and structs[typ]["size"] == size:
        need.add(typ)
        return f"{typ} {name};"
    if size in (1, 4) and re.fullmatch(r"(TEnumAsByte<.*>|E\w+)", typ):
        return f"{'uint8' if size == 1 else 'int32'} {name};  // {typ}"
    return f"uint8 {name}_raw[0x{size:x}];  // {typ}"


def main(dump):
    text = Path(dump).read_text("utf-8", "replace")
    types = {}
    for m in re.finditer(r"^(class|struct) (\w+)(?: : public (\w+))?[^\n]*\n\{(.*?)^\};[^\n]*", text, re.M | re.S):
        size = re.search(r"// Size: 0x([0-9A-Fa-f]+)", m[0])
        fields = [(f[0], f[1], int(f[2], 16), int(f[3], 16)) for f in re.findall(
            r"^\s+(\S.*?)\s+(\w+)(?:\[\w+\])?;\s*// 0x([0-9A-Fa-f]+) \(size: 0x([0-9A-Fa-f]+)\)", m[4], re.M)]
        types[m[2]] = {"base": m[3], "fields": fields, "size": int(size[1], 16) if size else None}
    structs = {k: v for k, v in types.items() if k.startswith("F") and v["size"]}
    (INC / "types").mkdir(parents=True, exist_ok=True)
    (INC / "methods").mkdir(exist_ok=True)
    (INC / "core.h").write_text(CORE, "utf-8", newline="\n")
    for name, t in types.items():
        fields, base = list(t["fields"]), types.get(t["base"])
        while base:
            fields += base["fields"]
            base = types.get(base["base"])
        fields.sort(key=lambda f: f[2])
        need, body, asserts, at = set(), [], [], 0
        for typ, field, off, size in fields:
            if off < at:
                continue        # flag bits sharing one byte: only the first is listed
            if off > at:
                body.append(f"    uint8 unknown_{at:03x}[0x{off - at:x}];")
            line = declare(typ, field, size, structs, need)
            body.append(f"    {line:<60}// 0x{off:03x}" if "//" not in line else f"    {line}, 0x{off:03x}")
            real = field + ("_raw" if "_raw[" in line else "")
            asserts.append(f"static_assert(offsetof({name}, {real}) == 0x{off:x}, \"layout\");")
            at = off + size
        if t["size"] and at < t["size"]:
            body.append(f"    uint8 unknown_{at:03x}[0x{t['size'] - at:x}];")
        if t["size"]:
            asserts.append(f"static_assert(sizeof({name}) == 0x{t['size']:x}, \"layout\");")
        need.discard(name)
        includes = "".join(f'#include "types/{n}.h"\n' for n in sorted(need))
        methods = "" if name.startswith("F") else f'\n#include "methods/{name}.h"\n'
        parent = f" (Unreal parent: {t['base']})" if t["base"] else ""
        if (INC / "types" / f"{name}.h").exists():
            continue            # people may have named more fields in it
        (INC / "types" / f"{name}.h").write_text(
            f"#pragma once\n// Known fields of {name}{parent}. To name more, split an unknown_ block.\n#include \"core.h\"\n{includes}\n"
            f"{'struct' if name.startswith('F') else 'class'} {name} {{\npublic:\n" + "\n".join(body) + f"\n{methods}}};\n\n"
            + "\n".join(asserts) + "\n", "utf-8", newline="\n")
        if methods and not (INC / "methods" / f"{name}.h").exists():
            (INC / "methods" / f"{name}.h").write_text(
                f"// Methods of {name}, declared here as people solve them. Included inside the class.\n", "utf-8", newline="\n")
    # The exe knows classes without Unreal's A/U prefix; put it back in the function list.
    prefixed = {k[1:]: k for k in types if k[0] in "AU"}
    path = ROOT / "functions.csv"
    rows = list(csv.DictReader(open(path, encoding="utf-8", newline="")))
    for r in rows:
        cls, sep, fn = r["name"].partition("::")
        if sep:
            r["name"] = prefixed.get(cls, cls) + sep + fn
    with open(path, "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, rows[0], lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    print(f"{len(types)} types")


if __name__ == "__main__":
    main(sys.argv[1])