#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: VS_VERSION_INFO  (source: ghidra; super index: null; reflection properties: 15)

template <typename T> class TArray;

struct VS_VERSION_INFO_Props {
    void* StructLength[2];  // unmapped type: word
    void* ValueLength[2];  // unmapped type: word
    void* StructType[2];  // unmapped type: word
    void* Info[32];  // unmapped type: WChar
    TArray<void*> Padding[2];  // unmapped type: Array<byte>
    void* Signature[4];  // unmapped type: dword
    TArray<void*> StructVersion[4];  // unmapped type: Array<word>
    TArray<void*> FileVersion[8];  // unmapped type: Array<word>
    TArray<void*> ProductVersion[8];  // unmapped type: Array<word>
    TArray<void*> FileFlagsMask[8];  // unmapped type: Array<dword>
    void* FileFlags[4];  // unmapped type: dword
    void* FileOS[4];  // unmapped type: dword
    void* FileType[4];  // unmapped type: dword
    void* FileSubtype[4];  // unmapped type: dword
    void* FileTimestamp[4];  // unmapped type: dword
};
