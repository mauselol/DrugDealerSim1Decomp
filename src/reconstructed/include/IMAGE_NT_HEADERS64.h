#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_NT_HEADERS64  (source: ghidra; super index: null; reflection properties: 3)

struct FStructName;  // placeholder: struct name not in reflection record
template <typename T> class TArray;

struct IMAGE_NT_HEADERS64_Props {
    TArray<void*> Signature[4];  // unmapped type: Array<Char>
    FStructName FileHeader[20];  // Struct name not in reflection record
    FStructName OptionalHeader[240];  // Struct name not in reflection record
};
