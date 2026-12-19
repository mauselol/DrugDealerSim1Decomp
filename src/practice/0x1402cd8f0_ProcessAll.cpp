// src: reasoned from original.asm (virtual call in an index loop)
// 0x1402cd8f0 - 49 bytes, flags /O2 /GS-
//
// The body walks i = 0 .. count-1 and dispatches this->slot7(i) on each step.
// The count lives at offset 0x48; the dispatch is vtable slot at 0x38 (slot 7).
// Comparisons use jbe/jb, so the count/index are unsigned.

struct Container {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(unsigned index);

    unsigned char reserved[0x40]; // members this function never touches (0x08..0x48)
    unsigned count;               // 0x48: number of entries to visit
};

void ProcessAll(Container* self) {
    for (unsigned i = 0; i < self->count; ++i)
        self->v7(i);
}
