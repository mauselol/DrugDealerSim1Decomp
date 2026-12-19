#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_DOS_HEADER  (source: ghidra; super index: null; reflection properties: 20)

template <typename T> class TArray;

struct IMAGE_DOS_HEADER_Props {
    TArray<void*> e_magic[2];  // unmapped type: Array<Char>
    void* e_cblp[2];  // unmapped type: word
    void* e_cp[2];  // unmapped type: word
    void* e_crlc[2];  // unmapped type: word
    void* e_cparhdr[2];  // unmapped type: word
    void* e_minalloc[2];  // unmapped type: word
    void* e_maxalloc[2];  // unmapped type: word
    void* e_ss[2];  // unmapped type: word
    void* e_sp[2];  // unmapped type: word
    void* e_csum[2];  // unmapped type: word
    void* e_ip[2];  // unmapped type: word
    void* e_cs[2];  // unmapped type: word
    void* e_lfarlc[2];  // unmapped type: word
    void* e_ovno[2];  // unmapped type: word
    TArray<void*> e_res_4[8];  // unmapped type: Array<word>; reflection name: 'e_res[4]'
    void* e_oemid[2];  // unmapped type: word
    void* e_oeminfo[2];  // unmapped type: word
    TArray<void*> e_res2_10[20];  // unmapped type: Array<word>; reflection name: 'e_res2[10]'
    void* e_lfanew[4];  // unmapped type: dword
    TArray<void*> e_program[64];  // unmapped type: Array<byte>
};
