#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_DEBUG_DIRECTORY  (source: ghidra; super index: null; reflection properties: 8)

struct IMAGE_DEBUG_DIRECTORY_Props {
    void* Characteristics[4];  // unmapped type: dword
    void* TimeDateStamp[4];  // unmapped type: dword
    void* MajorVersion[2];  // unmapped type: word
    void* MinorVersion[2];  // unmapped type: word
    void* Type[4];  // unmapped type: dword
    void* SizeOfData[4];  // unmapped type: dword
    void* AddressOfRawData[4];  // unmapped type: dword
    void* PointerToRawData[4];  // unmapped type: dword
};
