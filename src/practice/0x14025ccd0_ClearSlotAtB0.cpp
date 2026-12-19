// src: ghidra 0x14025ccd0
// Original size: 37 bytes
// Flags: /O2 /GS-
// Assembly analysis:
//   push rbx
//   sub rsp, 0x20
//   mov rbx, rdx          ; save 2nd arg (ptr to ptr)
//   add rcx, 0xB0         ; adjust this by 0xB0 (member offset)
//   mov rdx, [rdx]        ; dereference 2nd arg
//   call 0x14027d880      ; call target with (this+0xB0, *ptr)
//   mov [rbx], 0          ; null out original pointer
//   add rsp, 0x20
//   pop rbx
//   ret
// Q14: Preserves call frame (not tail-call) to match original call+ret shape at /O2; rbx used as callee-saved scratch for ptr_to_ptr across the call.

// Forward declaration of callee at 0x14027d880
extern "C" void Sub_14027D880(void* adjusted_this, void* dereferenced_ptr);

void Sub_14025CCD0(void* this_ptr, void** ptr_to_ptr) {
    void* adjusted_this = static_cast<char*>(this_ptr) + 0xB0;
    void* dereferenced = *ptr_to_ptr;
    Sub_14027D880(adjusted_this, dereferenced);
    *ptr_to_ptr = nullptr;
}
