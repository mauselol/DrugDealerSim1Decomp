#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_DIRECTORY_ENTRY_EXPORT  (source: ghidra; super index: null; reflection properties: 11)

struct IMAGE_DIRECTORY_ENTRY_EXPORT_Props {
    void* Characteristics[4];  // unmapped type: dword
    void* TimeDateStamp[4];  // unmapped type: dword
    void* MajorVersion[2];  // unmapped type: word
    void* MinorVersion[2];  // unmapped type: word
    void* Name[4];  // unmapped type: ImageBaseOffset32
    void* Base[4];  // unmapped type: dword
    void* NumberOfFunctions[4];  // unmapped type: dword
    void* NumberOfNames[4];  // unmapped type: dword
    void* AddressOfFunctions[4];  // unmapped type: ImageBaseOffset32
    void* AddressOfNames[4];  // unmapped type: ImageBaseOffset32
    void* AddressOfNameOrdinals[4];  // unmapped type: ImageBaseOffset32
};
