// src: reasoned 0x141bce160
// Reconstructed from original.asm (38 bytes): home-store rcx and edx, then a
// virtual dispatch through [vptr + 0x40] (slot 8) on the FIRST argument,
// forwarding the SECOND argument (a 32-bit int, seen as edx) as the parameter.
//
// Q8 (flag probe, byte evidence): the original is unoptimized code - it homes
// both args and reloads rcx twice and edx once, and keeps `call`+`ret`. Probed
// /O2 (and the /O* family): /O2 emits the 7-byte tail-jump
//   `mov rax,[rcx]; jmp qword [rax+0x40]`
// Only /Od /GS- reproduces the original 38 bytes exactly, so this source is
// verified byte-exact at /Od.

// Interface whose invoked method sits at vtable offset 0x40 (slot 8) and takes
// one int argument.
#define V(n) virtual void v##n() {}
struct IInvoker9 {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    virtual void v8(int value);
};

// src: reasoned - rcx is the object, edx is the int forwarded to slot 8.
void InvokeSlot8(IInvoker9* target, int value) {
    target->v8(value);
}
