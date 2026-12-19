// src: reasoned from original.asm (0x140759160, 61B)
// Refcounted release: Outer->Inner(+0x10). Inner = vptr(+0x00), refcount(+0x08), field0c(+0x0c), vslot0/vslot1.
// --refcount; if !=0 return. vslot0(). --field0c; if !=0 return. return vslot1(1) [tail call].
#include <cstdint>

struct Inner {
    virtual void v0() = 0;        // vtable slot 0 (+0x00 vptr)
    virtual void v1(int) = 0;     // vtable slot 1 (+8)
    int refcount;                 // +0x08
    int field0c;                  // +0x0c
};

struct Outer {
    char pad_0x00[0x10];
    Inner* inner;                 // +0x10
    void Release();
};

void Outer::Release() {
    Inner* inner = this->inner;
    if (inner == nullptr) return;
    if (--inner->refcount != 0) return;
    inner->v0();
    if (--inner->field0c != 0) return;
    return inner->v1(1);
}
