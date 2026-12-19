// src: reasoned from original.asm - forwards a data/count pair from one object
// into virtual slot 8 (vtable offset 0x40) of another, with two zero extras.

struct SourceView {
    void* Data;
    int Count;
};

struct Sink {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* data, int count, int flags, void* user);
};

void Forward(SourceView* source, Sink* sink) {
    sink->Slot8(source->Data, source->Count, 0, nullptr);
}
