// Function: FUN_1405c13a0  VA: 0x1405c13a0  size: 8  class: unknown (native helper)
// src: reasoned (Ghidra decompile: return *param_1 != 0)
// Status: reconstructed
namespace dds_practice {
struct FObjectHandle { void* Value; };  // Q5 debt: private layout until shared header lands
bool IsValidHandle(const FObjectHandle* Handle) { return Handle->Value != nullptr; }
}
