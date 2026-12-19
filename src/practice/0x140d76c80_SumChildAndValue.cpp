// Function: SumChildAndValue  VA: 0x140d76c80  size: 38
// src: reasoned - loads the object pointer at [this+0x5d0], calls its vtable slot 0x60,
// adds the qword field at [this+0x188] to the result and returns the sum.

struct Outer;

// src: reasoned - polymorphic child; slot 0x60 (index 12) is the only member called.
struct Inner {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual long long GetValue();
};

// src: reasoned - only +0x188 (qword) and +0x5d0 (object pointer) are touched;
// the rest of the object is opaque padding at its real offsets.
struct Outer {
    unsigned char Unknown000[0x188];
    long long Value;                       // +0x188
    unsigned char Unknown190[0x5d0 - 0x190];
    Inner* Child;                          // +0x5d0
};

long long SumChildAndValue(Outer* Self) {
    Inner* child = Self->Child;
    long long base = Self->Value;
    return child->GetValue() + base;
}
