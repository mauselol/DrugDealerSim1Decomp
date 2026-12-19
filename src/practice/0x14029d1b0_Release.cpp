// src: reasoned 0x14029d1b0 - releases two reference-counted members of a holder.
// Evidence: loads [rcx] and [rcx+8]; for each non-null pointer loads its vtable and
// calls slot +0x20 (first) / tail-jumps to slot +0x28 (second) with argument 1.

struct RefCounted {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(int Flags);   // vtable +0x20
    virtual void Destroy(int Flags);   // vtable +0x28
};

struct Holder {
    RefCounted* First;   // +0x00
    RefCounted* Second;  // +0x08
};

void Reset(Holder* Self) {
    if (Self->First != nullptr) {
        Self->First->Release(1);
    }
    if (Self->Second != nullptr) {
        Self->Second->Destroy(1);
    }
}
