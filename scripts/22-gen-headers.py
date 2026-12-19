#!/usr/bin/env python3
"""
22-gen-headers.py - turn reflection.jsonl into C++ header stubs.

Input:  C:\\dds-root\\dds-decomp\\inventory\\reflection.jsonl (one JSON record per class:
        class, super index, functions, properties[{name,type,inner,...}]).
Output: one header per (deduped-by-class-name, keep-first) class into
        C:\\drugdealersimdecomp\\src\\reconstructed\\include\\<ClassName>.h,
        plus C:\\dds-root\\dds-decomp\\inventory\\reflection-summary.md.

Type map: Object->UObject*, Array->TArray<inner>, Byte->uint8_t, Bool->bool,
Int->int32_t, Float->float, Struct->FStructName (placeholder: the reflection
record carries no struct name), Str/String->FString, Name->FName, Text->FText.
Anything else (e.g. Interface in the current data) is unmapped: emitted as
void* with an inline note and collected into the unmapped report.

Usage: 22-gen-headers.py [--input PATH] [--out-dir PATH] [--summary PATH]
"""
import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

DEFAULT_INPUT = Path(r"C:\dds-root\dds-decomp\inventory\reflection.jsonl")
DEFAULT_OUT_DIR = Path(r"C:\drugdealersimdecomp\src\reconstructed\include")
DEFAULT_SUMMARY = Path(r"C:\dds-root\dds-decomp\inventory\reflection-summary.md")
MIN_HEADERS = 150

TYPE_MAP = {
    "Object": "UObject*",
    "Byte": "uint8_t",
    "Bool": "bool",
    "Int": "int32_t",
    "Float": "float",
    "Struct": "FStructName",
    "Str": "FString",
    "String": "FString",
    "Name": "FName",
    "Text": "FText",
}

CPP_KEYWORDS = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
    "bool", "break", "case", "catch", "char", "char16_t", "char32_t", "class",
    "compl", "concept", "const", "consteval", "constexpr", "constinit",
    "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype",
    "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
    "explicit", "export", "extern", "false", "float", "for", "friend", "goto",
    "if", "inline", "int", "long", "mutable", "namespace", "new", "noexcept",
    "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
    "protected", "public", "reflexpr", "register", "reinterpret_cast",
    "requires", "return", "short", "signed", "sizeof", "static",
    "static_assert", "static_cast", "struct", "switch", "synchronized",
    "template", "this", "thread_local", "throw", "true", "try", "typedef",
    "typeid", "typename", "union", "unsigned", "using", "virtual", "void",
    "volatile", "wchar_t", "while", "xor", "xor_eq",
}

def sanitize_ident(name, fallback):
    """Make a valid C++ identifier, preserving the original in comments."""
    s = re.sub(r"[^A-Za-z0-9_]+", "_", name or "")
    s = s.strip("_") or fallback
    if s[0].isdigit():
        s = "_" + s
    if s in CPP_KEYWORDS:
        s += "_"
    return s


def filename_for(class_name, used):
    base = re.sub(r"[^A-Za-z0-9_.\-]+", "_", class_name).strip("_") or "nameless"
    candidate = base
    n = 2
    while candidate.lower() in used:
        candidate = f"{base}_{n}"
        n += 1
    used.add(candidate.lower())
    return f"{candidate}.h"


def base_type(raw, unmapped):
    """Map a scalar (non-Array) reflection type name to C++."""
    if raw in TYPE_MAP:
        return TYPE_MAP[raw]
    unmapped[raw or "<missing>"] += 1
    return "void*"


def cpp_type(prop, unmapped):
    """Map one property record to its C++ type (without the field name)."""
    raw = (prop.get("type") or "").strip()
    if raw == "Array":
        inner = (prop.get("inner") or "").strip()
        if not inner:
            unmapped["<Array inner missing>"] += 1
            return "TArray<void*>"
        return f"TArray<{base_type(inner, unmapped)}>"
    return base_type(raw, unmapped)


def type_label(prop):
    """Human label for the summary, e.g. Array<Object>."""
    raw = (prop.get("type") or "<missing>").strip() or "<missing>"
    if raw == "Array":
        inner = (prop.get("inner") or "").strip()
        return f"Array<{inner}>" if inner else "Array"
    return raw


def array_suffix(prop):
    """Fixed-size array suffix if array_dim is a usable integer > 1.

    Current reflection.jsonl stores the literal string 'TArray' in
    array_dim for every property, so this is normally empty.
    """
    dim = prop.get("array_dim")
    if isinstance(dim, bool):
        return ""
    if isinstance(dim, int):
        n = dim
    elif isinstance(dim, str) and dim.strip().isdigit():
        n = int(dim.strip())
    else:
        return ""
    return f"[{n}]" if n > 1 else ""


def used_forward_needs(props):
    needs = set()
    for p in props:
        raw = (p.get("type") or "").strip()
        inner = (p.get("inner") or "").strip()
        raws = {raw, inner} if raw == "Array" else {raw}
        for r in raws:
            if r == "Object":
                needs.add("UObject")
            elif r == "Struct":
                needs.add("FStructName")
            elif r in ("Str", "String"):
                needs.add("FString")
            elif r == "Name":
                needs.add("FName")
            elif r == "Text":
                needs.add("FText")
            elif r in ("Byte", "Int"):
                needs.add("cstdint")
        if raw == "Array":
            needs.add("TArray")
    return needs


def render_header(rec, input_path, unmapped):
    class_name = rec["class"]
    props = rec.get("properties") or []
    needs = used_forward_needs(props)

    lines = []
    lines.append("#pragma once")
    lines.append(f"// src: reflection {input_path}")
    source = rec.get("source")
    sup = rec.get("super")
    lines.append(
        f"// Class: {class_name}  (source: {source}; "
        f"super index: {sup if sup is not None else 'null'}; "
        f"reflection properties: {len(props)})"
    )
    funcs = rec.get("functions") or []
    if funcs:
        lines.append(f"// Functions (reflection): {', '.join(funcs)}")
    lines.append("")

    if "cstdint" in needs:
        lines.append("#include <cstdint>")
        lines.append("")
    # Forward declarations, in a fixed order.
    if "UObject" in needs:
        lines.append("class UObject;")
    for name in ("FString", "FName", "FText"):
        if name in needs:
            lines.append(f"class {name};")
    if "FStructName" in needs:
        lines.append("struct FStructName;  // placeholder: struct name not in reflection record")
    if "TArray" in needs:
        lines.append("template <typename T> class TArray;")
    if needs - {"cstdint"}:
        lines.append("")

    # Fields in declared order; keep first on name collision (after sanitize).
    seen = {}
    fields = []
    skipped = []
    for idx, prop in enumerate(props):
        orig = prop.get("name") or ""
        ident = sanitize_ident(orig, f"Prop{idx}")
        if ident in seen:
            skipped.append(
                f"{orig or ident} ({type_label(prop)}, "
                f"kept field: {seen[ident]})"
            )
            continue
        seen[ident] = orig or ident
        ctype = cpp_type(prop, unmapped)
        suffix = array_suffix(prop)
        flags = (prop.get("flags") or "").strip()
        notes = []
        if ctype == "void*":
            notes.append(f"unmapped type: {(prop.get('type') or '<missing>')}")
        elif ctype == "TArray<void*>":
            inner = (prop.get("inner") or "<missing>").strip()
            notes.append(f"unmapped type: Array<{inner}>")
        if prop.get("type") == "Struct":
            notes.append("Struct name not in reflection record")
        if flags:
            notes.append(f"flags: {flags}")
        if ident != orig:
            notes.append(f"reflection name: {orig!r}")
        fields.append("    " + f"{ctype} {ident}{suffix};"
                      + (f"  // {'; '.join(notes)}" if notes else ""))

    if skipped:
        lines.append("// Duplicate property names skipped (keep-first):")
        for s in skipped:
            lines.append(f"//   - {s}")
        lines.append("")

    lines.append(f"struct {sanitize_ident(class_name, 'Class')}_Props {{")
    if fields:
        lines.extend(fields)
    else:
        lines.append("    // (no properties in reflection record)")
    lines.append("};")
    lines.append("")
    return "\n".join(lines), len(skipped)


def render_summary(records, input_path, out_dir, headers, unmapped,
                   duplicates, skipped_records, malformed, rows):
    total_props = sum(len(r.get("properties") or []) for r in records)
    zero = [r["class"] for r in records if not (r.get("properties") or [])]
    lines = []
    lines.append("# Reflection summary")
    lines.append("")
    lines.append(f"Input: `{input_path}`")
    lines.append(f"Generated headers: `{out_dir}` ({len(headers)} files)")
    lines.append("")
    lines.append(f"- Records read: {rows} "
                 f"({len(records)} unique classes kept)")
    lines.append(f"- Headers generated: {len(headers)}")
    lines.append(f"- Total properties (kept classes): {total_props}")
    lines.append(f"- Classes with no properties: {len(zero)}")
    if duplicates:
        lines.append(f"- Duplicate class records skipped (keep-first): "
                     f"{len(duplicates)} ({', '.join(duplicates)})")
    if skipped_records:
        lines.append(f"- Records skipped (no class name): {skipped_records}")
    if malformed:
        lines.append(f"- Malformed JSON lines skipped: {malformed}")
    lines.append(f"- Unmapped property types: "
                 + (", ".join(f"{k} x{v}" for k, v in
                               sorted(unmapped.items(), key=lambda kv: -kv[1]))
                    if unmapped else "none"))
    lines.append("")
    lines.append("## Per class")
    lines.append("")
    lines.append("| Class | Source | Super (index) | Props | Top types | Functions |")
    lines.append("|---|---|---|---|---|---|")
    for rec in records:
        props = rec.get("properties") or []
        counts = Counter(type_label(p) for p in props)
        top = ", ".join(f"{t} x{c}" for t, c in
                        counts.most_common()) or "-"
        funcs = rec.get("functions") or []
        sup = rec.get("super")
        def cell(s):
            return str(s).replace("|", "\\|").replace("\n", " ")
        lines.append(
            f"| {cell(rec['class'])} | {cell(rec.get('source') or '-')} | "
            f"{cell(sup if sup is not None else '-') } | {len(props)} | "
            f"{cell(top)} | {cell(', '.join(funcs) if funcs else '-')} |"
        )
    lines.append("")
    if zero:
        lines.append("## Classes with no properties")
        lines.append("")
        lines.append(", ".join(zero))
        lines.append("")
    if unmapped:
        lines.append("## Unmapped property types")
        lines.append("")
        for k, v in sorted(unmapped.items(), key=lambda kv: -kv[1]):
            examples = []
            for rec in records:
                for p in rec.get("properties") or []:
                    raw = (p.get("type") or "").strip()
                    inner = (p.get("inner") or "").strip()
                    if raw == k or (raw == "Array" and inner == k):
                        examples.append(f"{rec['class']}.{p.get('name')}")
                        if len(examples) >= 3:
                            break
                if len(examples) >= 3:
                    break
            lines.append(f"- `{k}` x{v} (e.g. {', '.join(examples)})")
        lines.append("")
    return "\n".join(lines) + "\n"


def main(argv=None):
    ap = argparse.ArgumentParser(description="Generate C++ header stubs from reflection.jsonl")
    ap.add_argument("--input", type=Path, default=DEFAULT_INPUT)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    ap.add_argument("--summary", type=Path, default=DEFAULT_SUMMARY)
    args = ap.parse_args(argv)

    if not args.input.exists():
        print(f"error: input not found: {args.input}", file=sys.stderr)
        return 1

    records = []
    seen_classes = set()
    duplicates = []
    skipped_records = 0
    malformed = 0
    rows = 0
    for lineno, line in enumerate(
            args.input.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not line.strip():
            continue
        rows += 1
        try:
            rec = json.loads(line)
        except json.JSONDecodeError as e:
            malformed += 1
            print(f"warning: skip malformed line {lineno}: {e}", file=sys.stderr)
            continue
        class_name = rec.get("class")
        if not class_name:
            skipped_records += 1
            print(f"warning: skip line {lineno}: missing class name",
                  file=sys.stderr)
            continue
        if class_name in seen_classes:
            duplicates.append(class_name)
            continue
        seen_classes.add(class_name)
        records.append(rec)

    args.out_dir.mkdir(parents=True, exist_ok=True)
    unmapped = Counter()
    headers = []
    collision_notes = 0
    used_filenames = set()
    for rec in records:
        text, n_skipped = render_header(rec, args.input, unmapped)
        collision_notes += n_skipped
        fname = filename_for(rec["class"], used_filenames)
        (args.out_dir / fname).write_text(text, encoding="utf-8")
        headers.append(fname)

    args.summary.parent.mkdir(parents=True, exist_ok=True)
    summary_text = render_summary(records, args.input, args.out_dir, headers,
                                  unmapped, duplicates, skipped_records,
                                  malformed, rows)
    args.summary.write_text(summary_text, encoding="utf-8")

    print(f"input records: {rows} (+{malformed} malformed skipped)")
    print(f"unique classes (keep-first): {len(records)}; "
          f"duplicates skipped: {len(duplicates)} {duplicates}")
    print(f"headers generated: {len(headers)} -> {args.out_dir}")
    print(f"property-name collisions noted/skipped: {collision_notes}")
    print(f"unmapped property types: "
          + (", ".join(f"{k} x{v}" for k, v in
                       sorted(unmapped.items(), key=lambda kv: -kv[1]))
             if unmapped else "none"))
    print(f"summary: {args.summary}")
    if len(headers) < MIN_HEADERS:
        print(f"SANITY FAILED: {len(headers)} headers < {MIN_HEADERS} required",
              file=sys.stderr)
        return 1
    print(f"SANITY OK: {len(headers)} headers >= {MIN_HEADERS}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
