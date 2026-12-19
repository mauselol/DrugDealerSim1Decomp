// src: reasoned 0x141bcc440
// Original size: 36 bytes; Flags: /O2 /GS- (accept_also /O2 /GS- /Gs0)
//
// Disassembly: the parameter is home-stored (mov [rsp+8],rcx), reloaded twice
// and dereferenced twice:
//   rax = *p ; rcx = *p ; rax = **p ; call [rax+0x30]
// So p points at an object whose first field is a pointer Q = *p; Q is the
// `this` of the call (rcx) and its vtable is [Q]; the callee is vtable slot 6
// (+0x30 = 6*8). Reconstructed as Outer::inner (Inner* at offset 0) calling
// Inner's 7th virtual (slots 0..6 declared).
//
// Byte evidence: the home store + duplicated reloads are unoptimized codegen.
// Probe MATCH at cl141 /Od (36/36); /O2 emits the 10-byte tail call
// (mov rax,[rcx]; mov rax,[rax]; jmp [rax+0x30]). Q8: /Od probe justified.
// Q5: Inner is a private view struct declaring only the vtable slots used.

struct Inner {
#define V(n) virtual void v##n() = 0;
    V(0) V(1) V(2) V(3) V(4) V(5) V(6)
#undef V
};

struct Outer {
    Inner* inner;  // +0x0
};

void Dispatch(Outer* outer) {
    outer->inner->v6();
}
