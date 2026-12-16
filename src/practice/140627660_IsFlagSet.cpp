// Function: FUN_140627660  VA: 0x140627660  size: 8  class: unknown (native helper)
// src: reasoned (Ghidra decompile: return *(char *)(param_1 + 0x28) != 0)
// Status: verified (byte-identical recompile: 80 79 28 00 0F 95 C0 C3)
namespace dds_practice {
struct FFlagOwner
{
    void*          VTable;   // +0x00
    unsigned long long Field08;  // +0x08
    unsigned long long Field10;  // +0x10
    unsigned long long Field18;  // +0x18
    unsigned long long Field20;  // +0x20
    bool           bFlag;    // +0x28
};
bool IsFlagSet(const FFlagOwner* Owner) { return Owner->bFlag != 0; }
}
