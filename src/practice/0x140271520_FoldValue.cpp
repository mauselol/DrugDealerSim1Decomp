// src: reasoned from original.asm 0x140271520
// 35 bytes: virtual call on the subobject at +8, deref the returned pointer,
// then fold the 64-bit value to 32 bits as lo + hi*0x17.
// Flags: /O2 /GS-

// Interface whose vtable slot 2 (+0x10) returns a pointer to a 64-bit value.
struct IValueSource {
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
};

struct Owner {
    int Field0;
    IValueSource Source8;  // vptr lives at +8
};

unsigned int FoldValue(Owner* self) {
    unsigned long long value =
        *static_cast<unsigned long long*>(self->Source8.Slot2());
    return static_cast<unsigned int>(value) +
           static_cast<unsigned int>(value >> 32) * 0x17;
}
