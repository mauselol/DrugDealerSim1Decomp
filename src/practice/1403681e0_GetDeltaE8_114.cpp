// Function: GetDeltaE8_114  VA: 0x1403681e0  size: 17  class: unknown (native helper, struct pointer at +0x28, dword fields at +0xe8 and +0x114)
// src: reasoned (Ghidra decompile: eax = *(int *)(*(void **)(param_1 + 0x28) + 0xe8) - *(int *)(*(void **)(param_1 + 0x28) + 0x114))
// Status: verified (byte-identical recompile: 48 8b 51 28 8b 82 e8 00 00 00 2b 82 14 01 00 00 c3)
// Original behaviour: reads two 32-bit fields from the struct reached at +0x28 and returns their difference.
//
// Byte match: yes

namespace dds_practice {

// Minimal named layout of the unknown outer type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FOuterOwner
{
    void*              VTable;          // +0x00
    // ... gap 0x08..0x20 (private)
    void*              StructAt28;      // +0x28
};

// Minimal named layout of the unknown inner struct. Private type (Q5 debt).
struct FInnerStruct
{
    void*              VTable;          // +0x00
    // ... gap 0x08..0xe0 (private)
    int                FieldE8;         // +0xe8
    // ... gap 0xec..0x114 (private)
    int                Field114;        // +0x114
};

int GetDeltaE8_114(const FOuterOwner* Owner)
{
    const FInnerStruct* S = reinterpret_cast<const FInnerStruct*>(Owner->StructAt28);
    int t = S->FieldE8 - S->Field114;
    return t;
}

}  // namespace dds_practice
