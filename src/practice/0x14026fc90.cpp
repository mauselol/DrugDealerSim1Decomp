// src: reasoned from original.asm 0x14026fc90
// 46 bytes: bounds/guard check (index < 1, child at +0x98 non-null), then a
// virtual call on the child (slot 1) whose bool result maps to 2 or 0.
// Flags: /O2 /GS-

struct IChild {
    virtual void Slot0();
    virtual bool IsReady();
};

struct Parent {
    char Pad00[0x98];
    IChild* Child98;
};

unsigned int Classify(Parent* self, int index) {
    if (index < 1 && self->Child98 != nullptr) {
        return self->Child98->IsReady() ? 2 : 0;
    }
    return 0;
}
