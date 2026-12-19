// src: reasoned (original.asm 0x141716f50, 40 bytes, /O2 /GS-)
// Ghidra signature "void()" misses the 'this' param (rcx is read); real shape
// is a method/free function on an object with a 73-slot vtable.
//
// Disassembly evidence:
//   mov rax, [rcx]          ; self->vftable
//   xor edx, edx            ; 2nd arg (rdx) = 0
//   mov rbx, rcx            ; save self across the call
//   call [rax + 0x240]      ; vftable slot 72 (0x240/8), one int arg
//   and byte [rbx+0xf1],0fd ; flags byte at +0xf1: clear bit 1
//   or  byte [rbx+0xf1],4   ; flags byte at +0xf1: set   bit 2
//
// Layout: vftable at +0, data starts at +8; flags must land at +0xf1, so
// 0xf1-8 = 0xe9 pad bytes precede it (same convention as matched packs
// 0x14026fc90 / 0x1402bfde0). Flag-bit names are reasoned (bit positions
// are evidence; the game's own names are unknown).

enum : unsigned char {
    kFlagBusy  = 0x02,   // bit 1 of the flags byte - cleared here
    kFlagReady = 0x04,   // bit 2 of the flags byte - set here
};

struct Widget {
#define V(n) virtual void v##n() {}
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
    V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
    V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
    V(56) V(57) V(58) V(59) V(60) V(61) V(62) V(63)
    V(64) V(65) V(66) V(67) V(68) V(69) V(70) V(71)
#undef V
    virtual void SignalState(int code) {}   // slot 72 -> vftable +0x240
    char Pad08[0xe9];                       // +0x08 .. +0xf0 (layout pad, Q4/Q5 debt)
    unsigned char Flags;                    // +0xf1
};

// Q14: two separate compound assignments keep the original's two memory
// read-modify-writes (and byte/or byte); one fused expression would become
// a load/modify/store through a register instead.
void ClearBusySetReady(Widget* self) {
    self->SignalState(0);            // call [rax+0x240] with rdx = 0
    self->Flags &= ~kFlagBusy;       // and byte [rbx+0xf1], 0xfd
    self->Flags |= kFlagReady;       // or  byte [rbx+0xf1], 0x04
}
