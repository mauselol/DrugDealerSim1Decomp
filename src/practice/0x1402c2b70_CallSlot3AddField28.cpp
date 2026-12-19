// src: reasoned â€” disassembly: virtual call at [vtable+0x18] on object at [this+8],
// then 16-bit add of (uint16)[this+0x28]+2 to low half of return value
// provenance: ghidra
// Q14: /O2 /GS-; real virtual call + arithmetic (not a tail call); frame kept by push/pop rbx + sub/add rsp
struct InnerView {
    virtual ~InnerView();
    virtual short VFunc01();
    virtual short VFunc02();
    virtual short TargetVFunc();  // expected vtable slot 3 -> offset 0x18
};

struct OuterView {
    void* VTable;           // +0x00
    InnerView* InnerObj;    // +0x08
    char pad_0x10[0x18];    // +0x10 .. +0x27
    unsigned short Field28; // +0x28
};

short CallSlot3AddField28(OuterView* self) {
    short callResult = self->InnerObj->TargetVFunc();
    return (short)(callResult + (short)(self->Field28 + 2));
}
