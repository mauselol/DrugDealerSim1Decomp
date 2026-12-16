// Function: FUN_140239520  VA: 0x140239520  size: 8  class: unknown (native helper)
// src: reasoned (Ghidra decompile: cmp qword ptr [rcx+8], rdx ; sete al ; ret)
// Status: reconstructed
// Original behaviour: compares the 64-bit field at +0x8 of the first argument
// against the second argument and returns the equality as a bool in AL.

namespace dds_practice {

// Minimal named layout of the unknown owner type: field at +0x8 is the
// compared handle. Private type until the real class lands in shared headers
// (Q5 debt, tracked).
struct FHandleOwner
{
    void*     VTable;  // +0x0
    long long Handle;  // +0x8
};

bool IsHandleEqual(const FHandleOwner* Owner, long long Handle)
{
    return Owner->Handle == Handle;
}

}  // namespace dds_practice
