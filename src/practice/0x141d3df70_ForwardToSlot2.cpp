// src: reasoned 0x141d3df70 - original.bin disassembly
// Original size: 40 bytes
// Pack flags: /O2 /GS- - the original bytes are an unoptimized /Od build
// (home stores of both register args + reload after the frame is set up).
// Q8 evidence: byte MATCH at cl141 /Od /GS- (see best_attempts.json);
// /O2 tail-collapses this to a 9-byte form, so the pack flags cannot
// reproduce the home-store shape from any source spelling.
//
// Virtual forwarder: takes (Self, Other), reloads both from their home
// slots, and calls vtable slot 2 (offset 0x10) of Self with (Self, Other).

struct IFwdTarget {
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2(void* Other) {} // vtable slot at offset 0x10
};

void ForwardToSlot2(IFwdTarget* Self, void* Other) {
    Self->Slot2(Other);
}
