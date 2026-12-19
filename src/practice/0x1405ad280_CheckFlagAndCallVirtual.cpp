// Reconstructed source for 0x1405ad280 (60 bytes)
// src: reasoned from original.asm

struct VTable_Unk2 {
    void* slots[56];  // 0-55 at +0x00 to +0x1b8
    void* pad_slot56; // +0x1c0 (slot 56 would be at +0x1c8, but we need 56 slots before it)
    void (__thiscall* slot56)(void*, void*);  // vtable+0x1c8
};

struct Object_Unk2 {
    VTable_Unk2* vtable;              // +0x00
    unsigned char pad_08[0x28 - 0x08]; // padding
    unsigned char field_28;           // +0x28, compared with 0x80
    unsigned char pad_29[0x90 - 0x29]; // padding
    void* field_90;                   // +0x90, pointer to object with flag at +0x28
    void* field_98;                   // +0x98, passed as 2nd arg to virtual call
    unsigned char pad_a0[0xa9 - 0xa0]; // padding
    unsigned char flag_a9;            // +0xa9, compared with 0
};

extern "C" unsigned char CheckFlagAndCallVirtual(Object_Unk2* this_) {
    if (this_->flag_a9 != 0) {
        auto* obj90 = static_cast<Object_Unk2*>(this_->field_90);
        if (obj90->field_28 & 8) {
            // virtual call: this_ in rcx, field_98 in rdx
            this_->vtable->slot56(this_, this_->field_98);
        }
    }
    // return (this_->field_28 < 0x80) as unsigned char
    return this_->field_28 < 0x80;
}
