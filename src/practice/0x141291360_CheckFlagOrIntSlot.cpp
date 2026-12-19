// src: reasoned 0x141291360 - disassembly: bit test on byte field +0x564 then
// virtual slot at vtable +0x498 returning int; both true paths return 1.

struct Object;

struct ObjectVTable {
    void* Slots[147];         // +0x000 .. +0x498
    int (*Slot147)(Object*);  // +0x498
};

struct Object {
    ObjectVTable* Vtbl;         // +0x00
    unsigned char Unknown08[0x55C];  // +0x08 .. +0x564
    unsigned char Flags;       // +0x564
};

bool Check(Object* Self) {
    if ((Self->Flags & 2) != 0) return true;
    if (Self->Vtbl->Slot147(Self) != 0) return true;
    return false;
}
