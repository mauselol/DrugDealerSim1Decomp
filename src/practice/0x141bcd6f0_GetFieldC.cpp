// 0x141bcd6f0 - boolean field getter at offset 0xc
// src: reasoned from original.asm

struct SomeClass {
    int unk0;      // offset 0
    int unk4;      // offset 4
    int unk8;      // offset 8
    int field_c;   // offset 0xc
    char GetFieldC() const;
};

char SomeClass::GetFieldC() const {
    // Q14: home store + stack frame + byte local suggests /Od codegen
    return field_c > 0;
}
