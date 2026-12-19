// src: reasoned from the original disassembly - conditionally dispatches to a
// virtual slot on a child object at +0xb8, then bumps an interlocked counter at +0x50.
// Original size: 37 bytes. Flags: /O2 /GS-.

#include <intrin.h>

struct IDispatchTarget {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

struct FStorage50 {
    unsigned char Bytes[0x50];
};

struct FRefCounted : FStorage50 {
    long ReferenceCount;
};

struct FStorage64 {
    unsigned char Bytes[0x64];
};

struct FObject : FRefCounted {
    FStorage64 BytesBeforeChild;
    IDispatchTarget* Child;

    void NotifyAndRetain();
};

void FObject::NotifyAndRetain() {
    if (Child != nullptr) {
        Child->Slot2();
    }
    _InterlockedIncrement(&ReferenceCount);
}
