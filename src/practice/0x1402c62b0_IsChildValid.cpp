// src: reasoned 0x1402c62b0 - null-guarded virtual dispatch returning bool.
// Shape: if (Self->SubObject) return Self->SubObject->IsValid(); return false;

// Minimal vtable skeleton: one virtual per slot up to the dispatched slot.
struct FChildObject {
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual bool IsValid();  // slot 0x58
};

struct FOwnerObject {
    char Pad00[0x38];
    FChildObject* Child;  // +0x38
};

bool IsChildValid(FOwnerObject* Self) {
    FChildObject* Child = Self->Child;
    return Child && Child->IsValid();
}
