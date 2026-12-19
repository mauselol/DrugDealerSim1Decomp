// src: reasoned 0x1402c6530 - null-guarded virtual dispatch returning bool.
// Shape: if (Self->SubObject) return Self->SubObject->IsReady(); return false;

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
    virtual void Slot58();
    virtual bool IsReady();  // slot 0x60
};

struct FOwnerObject {
    char Pad00[0x38];
    FChildObject* Child;  // +0x38
};

bool IsChildReady(FOwnerObject* Self) {
    FChildObject* Child = Self->Child;
    return Child && Child->IsReady();
}
