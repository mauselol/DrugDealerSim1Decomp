// src: reasoned from original.asm
// Original size: 72 bytes
// Flags: /Od /GS- (unoptimized - home stores, redundant loads)
// Assembly: arg1 in rcx (pointer to struct with vptr at 0x0, field18 at 0x18)
// Returns: if field18 >= 0x10 then *arg1 else arg1

struct Arg1 {
    void* vptr;       // 0x00 - first field is pointer (vptr)
    long long _pad0;  // 0x08
    long long _pad1;  // 0x10
    size_t field18;   // 0x18
    // other fields...
};

void* GetConditionalPointer(Arg1* arg1) {
    // Locals matching original stack layout:
    // [rsp] = saved_arg1
    // [rsp+8] = result
    // [rsp+0x10] = mystery (read in true branch, uninitialized)
    Arg1* saved_arg1 = arg1;
    void* mystery;  // Uninitialized local at [rsp+0x10]
    void* result;   // Result at [rsp+8]
    
    // Branch: if (field18 >= 0x10) true_branch; else false_branch
    // Original uses jb (jump if below) to false branch, so true branch is fall-through
    if (saved_arg1->field18 >= 0x10) {
        // True branch (fall-through in original)
        result = mystery;            // Load mystery from [rsp+0x10]
        result = saved_arg1->vptr;   // *arg1 = vptr at offset 0
    } else {
        // False branch (jb target in original)
        result = saved_arg1;
    }
    return result;
}

// Q14: Branch polarity matches original (jb to false branch).
// Mystery local at [rsp+0x10] read but not written matches original dead load.
// Arg1 struct has vptr at offset 0 to match mov rax,[rax] dereference.
