// Reconstructed from 0x140278310 (37 bytes)
// Original asm:
//   sub rsp, 0x38
//   xor eax, eax
//   mov byte [rsp+0x20], 1
//   mov qword [rsp+0x24], rax
//   lea r9, [rsp+0x20]
//   mov word [rsp+0x2c], ax
//   mov rax, [rcx]
//   call qword [rax+0x38]
//   add rsp, 0x38
//   ret

// Function takes 4 params per x64 ABI (rcx, rdx, r8, r9)
// rcx = This (object with vtable)
// rdx = Param2 (passed through to vfunc)
// r8  = Param3 (passed through to vfunc)
// r9  = Param4 (DISCARDED, replaced with &ctx)
// Stack frame: 0x38 bytes total (0x30 needed + 8 for 16-byte alignment)
//   [rsp+0x00-0x1f]: CallbackPrefix (32 bytes, unused in this path)
//   [rsp+0x20-0x2f]: CallbackContext (16 bytes, packed/unaligned)
//     +0x00: byte  = 1
//     +0x04: qword = 0 (unaligned at +4!)
//     +0x0c: word  = 0
//   [rsp+0x30-0x37]: alignment padding (8 bytes)
// VTable at [rcx], target at offset 0x38 (7th entry, index 7)
// VFunc signature: void(void* This, void* Param2, void* Param3, Context* ctx)

#pragma pack(push, 1)
struct CallbackContext {
    unsigned char Flags;         // +0x00 = 1
    unsigned char Pad0[3];       // +0x01-0x03
    unsigned long long Data;     // +0x04 = 0 (unaligned!)
    unsigned short Padding;      // +0x0c = 0
    unsigned char Pad1[2];       // +0x0e-0x0f
}; // size 0x10
#pragma pack(pop)

// 32-byte prefix - purpose unknown in this path, but required for frame layout
// Q4: Named fields at real offsets matching stack layout
struct CallbackPrefix {
    unsigned long long Prefix0;  // +0x00
    unsigned long long Prefix1;  // +0x08
    unsigned long long Prefix2;  // +0x10
    unsigned long long Prefix3;  // +0x18
}; // size 0x20

using VirtualFn = void(*)(void*, void*, void*, CallbackContext*); // rcx, rdx, r8, r9

// Q14: Preserve call frame (single-expression call) to match original's call + ret sequence
// src: reasoned - vtable at [rcx], 7th entry at offset 0x38, passes through rdx/r8
void SetupCallbackAndInvoke2(void* This, void* Param2, void* Param3, void* Param4) {
    (void)Param4; // Q5: Param4 discarded (original overwrites r9 with &ctx)
    
    CallbackPrefix prefix; // 32 bytes at [rsp+0x00] - uninitialized, matches original
    CallbackContext ctx;   // 16 bytes at [rsp+0x20] (packed, no alignment padding)
    
    ctx.Flags = 1;    // mov byte [rsp+0x20], 1
    ctx.Data = 0;     // mov qword [rsp+0x24], rax (rax=0)
    ctx.Padding = 0;  // mov word [rsp+0x2c], ax (ax=0)

    // Q14: Single-expression call preserves call frame (no tail-call)
    // Original: mov rax, [rcx]; call qword [rax+0x38]
    // Forward Param2 (rdx) and Param3 (r8), set r9=&ctx
    (reinterpret_cast<VirtualFn*>(*reinterpret_cast<void**>(This)))[7](This, Param2, Param3, &ctx);
}
