// src: reasoned 0x1412815e0 - disassembly: bit test on byte field +0xa8 then
// virtual slot at vtable +0x1b0; both true paths return 1.

struct Object;

struct ObjectVTable {
    void* Slots[54];           // +0x000 .. +0x1b0
    bool (*Slot054)(Object*);  // +0x1b0
};

struct Object {
    ObjectVTable* Vtbl;   // +0x00
    void* Unknown08[20];  // +0x08 .. +0xa8
    unsigned char Flags;  // +0xa8
};

bool Check(Object* Self) {
    if ((Self->Flags & 8) != 0) return true;
    if (Self->Vtbl->Slot054(Self)) return true;
    return false;
}
