// src: reasoned from original.asm
// Original size: 35 bytes
// Flags: /Od /GS- (unoptimized build; /O2 tail-calls to jmp, losing home stores + call frame)
// Virtual forwarder: takes (unused, obj), calls obj->vtable[4](obj)
// Q14: original has home stores (mov [rsp+8],rcx; mov [rsp+10],rdx) and call frame (sub rsp,28; call; add rsp,28; ret)
//      only /Od preserves this - /O2 emits 10B tail-jmp (mov rax,[rdx]; mov rcx,rdx; jmp [rax+20])

struct IVTable4 {
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual void Slot4() {}  // offset 0x20
};

void ForwardSlot4(void* unused, IVTable4* obj) {
    (void)unused;
    obj->Slot4();
}
