// src: reasoned 0x140d7b4a0
// Shape: load [this+8], virtual call through slot 8 (vtable offset 0x40) with
// six bool arguments: two forwarded from the caller (rdx/r8), four constant true
// (r9b and three stack bytes at [rsp+0x20]/[rsp+0x28]/[rsp+0x30]).
// Original size: 37 bytes; flags /O2 /GS-.

struct ISubject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Apply(bool a, bool b, bool c, bool d, bool e, bool f);
};

struct IHolder {
    virtual void Call(bool a, bool b);
    ISubject* Subject;  // offset 8
};

void IHolder::Call(bool a, bool b) {
    Subject->Apply(a, b, true, true, true, true);
}
