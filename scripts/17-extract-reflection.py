#!/usr/bin/env python3
"""
17-extract-reflection.py - turn UAssetGUI JSON exports into reflection records.
For each JSON: classes (exports with FuncMap / _C names), their properties
(Property exports: name, PropertyClass, ArrayDim, ElementSize, flags) and
functions (FuncMap). Writes one JSONL row per class into the output file.

Usage: 17-extract-reflection.py <json-file-or-dir> [out.jsonl]
"""
import json, sys
from pathlib import Path


def class_records(doc, src):
    ex = doc.get("Exports") or []
    # map export index -> object name for property ownership
    def tname(p):
        raw = p.get("$type") or ""
        return raw.split(",")[0].split(".")[-1].removeprefix("U").removesuffix("Property") or None

    by_name = {}
    for e in ex:
        p = e.get("Property")
        if not p:
            continue
        name, t = e.get("ObjectName"), tname(p)
        rec = {"name": name, "type": t, "inner": None,
               "array_dim": p.get("ArrayDim"), "element_size": p.get("ElementSize"),
               "flags": p.get("PropertyFlags")}
        old = by_name.get(name)
        if old is None:
            by_name[name] = rec
        elif t == "Array" and old.get("type") != "Array":
            rec["inner"] = old.get("type")
            by_name[name] = rec
        elif old.get("type") == "Array" and rec.get("inner") is None:
            old["inner"] = t
    props = list(by_name.values())
    out = []
    for e in ex:
        if "FuncMap" not in e and not (e.get("ObjectName") or "").endswith("_C"):
            continue
        out.append({
            "source": src,
            "class": e.get("ObjectName"),
            "super": e.get("SuperStruct"),
            "functions": [f[0] for f in (e.get("FuncMap") or [])],
            "property_count": len(props),
            "properties": props[:400],
        })
    return out


def main(argv):
    src = Path(argv[0])
    out = Path(argv[1]) if len(argv) > 1 else Path(r"C:\dds-root\dds-decomp\inventory\reflection.jsonl")
    files = sorted(src.glob("*.json")) if src.is_dir() else [src]
    n = 0
    with open(out, "a", encoding="utf-8") as fh:
        for f in files:
            try:
                doc = json.loads(f.read_text(encoding="utf-8-sig"))
            except Exception as e:
                print(f"skip {f.name}: {e}")
                continue
            for rec in class_records(doc, f.name):
                fh.write(json.dumps(rec) + "\n")
                n += 1
    print(f"wrote {n} class records from {len(files)} file(s) -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
