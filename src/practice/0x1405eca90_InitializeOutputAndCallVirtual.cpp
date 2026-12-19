// Reconstructed source for 0x1405eca90 (46 bytes)
// src: reasoned from original.asm

struct VTable_Unk {
    void* slot0;
    void* slot1;
    void (__thiscall* slot2)(void*, void*);  // vtable+0x10: thiscall with extra pointer arg
};

struct Object_Unk {
    VTable_Unk* vtable;           // +0x00
    unsigned long long field_08;  // +0x08
    unsigned long long field_10;  // +0x10
    unsigned long long field_18;  // +0x18
    unsigned long long field_20;  // +0x20
    unsigned char flag28;         // +0x28, bit 0 tested
};

extern "C" Object_Unk* InitializeOutputAndCallVirtual(Object_Unk* this_, void* out_ptr) {
    if (this_->flag28 & 1) {
        int zero = 0;  // forces xor eax,eax
        *static_cast<int*>(out_ptr) = -1;
        *reinterpret_cast<int*>(static_cast<char*>(out_ptr) + 4) = zero;
        *reinterpret_cast<int*>(static_cast<char*>(out_ptr) + 8) = zero;
    }
    void* adjusted_ptr = static_cast<char*>(out_ptr) + 0x10;
    // virtual call: this_ in rcx, adjusted_ptr in rdx
    this_->vtable->slot2(this_, adjusted_ptr);
    return this_;
}
