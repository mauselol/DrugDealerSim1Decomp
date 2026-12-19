#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_SECTION_HEADER  (source: ghidra; super index: null; reflection properties: 10)

template <typename T> class TArray;

struct IMAGE_SECTION_HEADER_Props {
    TArray<void*> Name[8];  // unmapped type: Array<Char>
    void* Misc[4];  // unmapped type: Misc
    void* VirtualAddress[4];  // unmapped type: ImageBaseOffset32
    void* SizeOfRawData[4];  // unmapped type: dword
    void* PointerToRawData[4];  // unmapped type: dword
    void* PointerToRelocations[4];  // unmapped type: dword
    void* PointerToLinenumbers[4];  // unmapped type: dword
    void* NumberOfRelocations[2];  // unmapped type: word
    void* NumberOfLinenumbers[2];  // unmapped type: word
    void* Characteristics[4];  // unmapped type: Enum
};
