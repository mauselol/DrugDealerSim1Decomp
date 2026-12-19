// src: reasoned 0x141bd9e80
// Reconstructed from original.asm (35 bytes): home-store both register args,
// then a virtual dispatch through [vptr + 0x18] on the SECOND argument, with a
// kept call+ret frame.
//
// Q8 (flag probe, byte evidence): the original is unoptimized code - it homes
// rcx (which is dead: never reloaded) and rdx, reloads rdx from its home slot
// twice, and keeps `call`+`ret` instead of a tail jump. Probed /O2 /O1 /Os /Ox
// /Ob0 /Oy- (each /GS-): ALL emit the same 10-byte tail-jump
//   `mov rax,[rdx]; mov rcx,rdx; jmp qword [rax+0x18]`
// Only /Od /GS- reproduces the original 35 bytes exactly, so this source is
// verified byte-exact at /Od.

// Interface whose invoked method sits at vtable offset 0x18 (slot 3).
#define V(n) virtual void v##n() {}
struct IInvoker4 {
    V(0) V(1) V(2) V(3)
};

// src: reasoned - rcx (context) is homed but never read; the object is rdx.
void InvokeSlot3(void* context, IInvoker4* target) {
    (void)context;
    target->v3();
}
