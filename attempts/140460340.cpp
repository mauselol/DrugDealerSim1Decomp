// address: 0x140460340
// name: Unknown_140460340
// attempt: 53 of 59 bytes right, 14 of 15 instructions match
// Another constructor of an unnamed class (vtable 0x141fa8320): base constructor
// Unknown_0x141174200, install the vtable at [this], then xor eax,eax, set bit 2 of the
// byte at +0x34, clear the dword at +0x328 from eax and the qwords at +0x330/+0x338 from
// rax (still 0 from the xor), and return this.
// The statement order matches the game's instruction order: vtable store, then xor, then
// the flag store. A plain `uint32 zz = 0;` defers `xor eax,eax` to its first use (after
// the `or`), so the xor comes from inlining `Zero()` right where the game needs it.
// uses: Unknown_0x141174200 = 0x141174200
// uses: VTable_0x141fa8320 = 0x141fa8320
#include "core.h"

void* Unknown_0x141174200(void* this_ptr);
extern void* const VTable_0x141fa8320[];

static inline uint32 Zero()
{
    return 0;   // inlines to `xor eax, eax` at the call site
}

void* Unknown_140460340(void* this_ptr)
{
    Unknown_0x141174200(this_ptr);
    *(void**)this_ptr = (void*)VTable_0x141fa8320;
    uint32 zz = Zero();   // xor eax, eax here, before the `or` store
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(uint32*)(bytes + 0x328) = zz;
    *(uint64*)(bytes + 0x330) = zz;
    *(uint64*)(bytes + 0x338) = zz;
    return this_ptr;
}
