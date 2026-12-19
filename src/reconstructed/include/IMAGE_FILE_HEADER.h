#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_FILE_HEADER  (source: ghidra; super index: null; reflection properties: 7)

struct IMAGE_FILE_HEADER_Props {
    void* Machine[2];  // unmapped type: word
    void* NumberOfSections[2];  // unmapped type: word
    void* TimeDateStamp[4];  // unmapped type: dword
    void* PointerToSymbolTable[4];  // unmapped type: dword
    void* NumberOfSymbols[4];  // unmapped type: dword
    void* SizeOfOptionalHeader[2];  // unmapped type: word
    void* Characteristics[2];  // unmapped type: word
};
