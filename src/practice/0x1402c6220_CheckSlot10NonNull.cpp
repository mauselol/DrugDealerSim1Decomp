// src: reasoned â€” null-check [this+0x38], virtual call at [vtable+0x50] (slot 10),
// branchy bool: if (inner->func()) return true; return false;
// provenance: ghidra
// Q14: /O2 /GS-; null-guard branch + virtual call; frame is sub/add rsp only (no push/pop needed)
struct InnerView {
    virtual ~InnerView();
    virtual bool VFunc01();
    virtual bool VFunc02();
    virtual bool VFunc03();
    virtual bool VFunc04();
    virtual bool VFunc05();
    virtual bool VFunc06();
    virtual bool VFunc07();
    virtual bool VFunc08();
    virtual bool VFunc09();
    virtual bool TargetVFunc();  // slot 10 -> offset 0x50
};

struct OuterView {
    void* VTable;          // +0x00
    char pad_0x08[0x30];   // +0x08 .. +0x37
    InnerView* Field0x38;  // +0x38
};

bool CheckSlot10NonNull(OuterView* self) {
    InnerView* inner = self->Field0x38;
    if (inner == nullptr) return false;
    if (inner->TargetVFunc()) return true;
    return false;
}
