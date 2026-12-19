// Function: ReadChildValue  VA: 0x140d74dd0  size: 35
// src: reasoned - disassembly shows a virtual dispatch through the object stored at
// [this+0x10] (vtable slot 0x70), the qword result written through the third argument,
// and the inverted sign bit returned (shr 63 / xor 1) - i.e. "sign bit is clear".
// The int return type is required: a bool return makes cl141 fold the test into
// `test rax,rax; setns al`, while the shipping build materialises (value >> 63) ^ 1.

struct Outer;

// src: reasoned - the child object is polymorphic; slot 0x70 (index 14) is the only
// member observed being called, so the earlier slots are declared to place it.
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
    virtual void Slot12();
    virtual void Slot13();
    virtual unsigned long long GetValue(int Id);
};

// src: reasoned - only the pointer at +0x10 is touched; +0x00/+0x08 are opaque qwords.
struct Outer {
    void* Field00;   // +0x00
    void* Field08;   // +0x08
    Inner* Child;    // +0x10
};

int ReadChildValue(Outer* Self, int Id, unsigned long long* Out) {
    unsigned long long value = Self->Child->GetValue(Id);
    *Out = value;
    return (value >> 63) ^ 1;
}
