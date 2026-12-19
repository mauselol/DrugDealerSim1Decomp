#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_OPTIONAL_HEADER64  (source: ghidra; super index: null; reflection properties: 30)

struct FStructName;  // placeholder: struct name not in reflection record
template <typename T> class TArray;

struct IMAGE_OPTIONAL_HEADER64_Props {
    void* Magic[2];  // unmapped type: word
    void* MajorLinkerVersion;  // unmapped type: byte
    void* MinorLinkerVersion;  // unmapped type: byte
    void* SizeOfCode[4];  // unmapped type: dword
    void* SizeOfInitializedData[4];  // unmapped type: dword
    void* SizeOfUninitializedData[4];  // unmapped type: dword
    void* AddressOfEntryPoint[4];  // unmapped type: ImageBaseOffset32
    void* BaseOfCode[4];  // unmapped type: ImageBaseOffset32
    void* ImageBase[8];  // unmapped type: Pointer
    void* SectionAlignment[4];  // unmapped type: dword
    void* FileAlignment[4];  // unmapped type: dword
    void* MajorOperatingSystemVersion[2];  // unmapped type: word
    void* MinorOperatingSystemVersion[2];  // unmapped type: word
    void* MajorImageVersion[2];  // unmapped type: word
    void* MinorImageVersion[2];  // unmapped type: word
    void* MajorSubsystemVersion[2];  // unmapped type: word
    void* MinorSubsystemVersion[2];  // unmapped type: word
    void* Win32VersionValue[4];  // unmapped type: dword
    void* SizeOfImage[4];  // unmapped type: dword
    void* SizeOfHeaders[4];  // unmapped type: dword
    void* CheckSum[4];  // unmapped type: dword
    void* Subsystem[2];  // unmapped type: word
    void* DllCharacteristics[2];  // unmapped type: word
    void* SizeOfStackReserve[8];  // unmapped type: qword
    void* SizeOfStackCommit[8];  // unmapped type: qword
    void* SizeOfHeapReserve[8];  // unmapped type: qword
    void* SizeOfHeapCommit[8];  // unmapped type: qword
    void* LoaderFlags[4];  // unmapped type: dword
    void* NumberOfRvaAndSizes[4];  // unmapped type: dword
    TArray<FStructName> DataDirectory[128];
};
