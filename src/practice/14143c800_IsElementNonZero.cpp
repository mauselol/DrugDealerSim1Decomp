// Function: IsElementNonZero  VA: 0x14143c800  size: 12  class: unknown (native helper)
// src: reasoned (Ghidra decompile: return *(longlong *)(param_1 + 0x20 + (ulonglong)param_2 * 8) != 0)
// Status: verified (byte-identical recompile: 8b c2 48 83 7c c1 20 00 0f 95 c0 c3)
// Original behaviour: reads the 64-bit entry at index Index of the pointer array
// at +0x20 and returns whether it is non-zero.
//
// Byte match: yes

namespace dds_practice {

// Minimal named layout of the unknown owner type: the pointer array starts at
// +0x20. Private type until the real class lands in shared headers (Q5 debt).
struct FElementArrayOwner
{
    void*              VTable;     // +0x00
    unsigned long long Field08;    // +0x08
    unsigned long long Field10;    // +0x10
    unsigned long long Field18;    // +0x18
    void*              Elements[1]; // +0x20
};

bool IsElementNonZero(const FElementArrayOwner* Owner, unsigned int Index)
{
    return Owner->Elements[Index] != nullptr;
}

}  // namespace dds_practice
