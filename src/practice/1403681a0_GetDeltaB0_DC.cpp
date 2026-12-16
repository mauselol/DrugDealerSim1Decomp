// Function: GetDeltaB0_DC  VA: 0x1403681a0  size: 17  class: unknown (native helper, struct pointer at +0x28, dword fields at +0xb0 and +0xdc)
// src: reasoned (Ghidra decompile: eax = *(int *)(*(void **)(param_1 + 0x28) + 0xb0) - *(int *)(*(void **)(param_1 + 0x28) + 0xdc))
// Status: verified (byte-identical recompile: 48 8b 51 28 8b 82 b0 00 00 00 2b 82 dc 00 00 00 c3)
// Original behaviour: reads two 32-bit fields from the struct reached at +0x28 and returns their difference.
//
// Byte match: yes

namespace dds_practice {

// Minimal named layout of the unknown outer type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FOuterOwner
{
    void*              VTable;          // +0x00
    unsigned char      Pad08[0x20];     // +0x08..0x28 (private)
    void*              StructAt28;      // +0x28
};

// Minimal named layout of the unknown inner struct. Private type (Q5 debt).
struct FInnerStruct
{
    void*              VTable;          // +0x00
    unsigned char      Pad08[0xa8];     // +0x08..0xb0 (private)
    int                FieldB0;         // +0xb0
    unsigned char      PadB4[0x28];     // +0xb4..0xdc (private)
    int                FieldDC;         // +0xdc
};

int GetDeltaB0_DC(const FOuterOwner* Owner)
{
    const FInnerStruct* S = reinterpret_cast<const FInnerStruct*>(Owner->StructAt28);
    int t = S->FieldB0 - S->FieldDC;
    return t;
}

}  // namespace dds_practice
