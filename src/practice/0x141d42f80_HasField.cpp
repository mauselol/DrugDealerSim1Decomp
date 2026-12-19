// src: reasoned 0x141d42f80 (40B)
// original.asm: mov [rsp+8],rcx; sub rsp,0x18; mov rax,[rsp+0x20];
//   cmp qword [rax+0x10],0; je; mov byte [rsp],1; jmp; mov byte [rsp],0;
//   movzx eax,byte[rsp]; add rsp,0x18; ret
//
// Returns 1 iff the pointer field at a1+0x10 is non-null, else 0.
//
// BUILD FLAGS: this function is unoptimized (/Od). Evidence: the home store
// (mov [rsp+8],rcx), the 0x18 frame, and the byte-typed result local written
// with c6 (mov byte [rsp],imm8) are /Od codegen. /O2 collapses it to the 8-byte
// "cmp [rcx+0x10],0; setne al; ret" and cannot reproduce these 40 bytes.
// Verified byte-identical to original.bin at /Od /GS- (see best_attempts.json).
// The return is byte-typed (unsigned char): a bool return makes v141 /Od emit a
// dword result slot (c7) instead of the original's byte slot (c6).

struct OwnerView {        // a1
    char  pad_000[0x10];  // Q5: private view, real offsets
    void* Field_10;       // +0x10 : tested for non-null
};

unsigned char HasField(OwnerView* a1) {
    return a1->Field_10 != nullptr;
}
