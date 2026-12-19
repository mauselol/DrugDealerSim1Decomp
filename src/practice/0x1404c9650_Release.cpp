// src: reasoned from original.asm (50B, /O2 /GS-)
// Releases a counted reference: notify the first object, drop the count,
// then release the second object when present.

#include <intrin.h>

struct RefCounted {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct Holder {
    unsigned char reserved0[8]; // members this function never touches
    RefCounted* first;          // +0x08
    long count;                 // +0x10, shared reference count
    unsigned char reserved14[4];
    RefCounted* second;         // +0x18

    void Release();
};

void Holder::Release() {
    first->v3();
    _InterlockedDecrement(&count);
    if (second)
        second->v2();
}
