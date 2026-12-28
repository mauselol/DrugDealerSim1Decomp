// address: 0x14045e5a0
// name: Unknown_14045e5a0
// attempt: 23 of 46 bytes right, 10 of 13 instructions match
// No known name and no clue which class this constructor belongs to: same vtable 0x141fa1968 as
// Unknown_1404628f0, but clears byte [this+0x34] bit 1 and zeroes qword [this+0x328].
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void Unknown_141174200(void* self);
extern uint64 VTable_141fa1968;

void* Unknown_14045e5a0(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    void* vt = &VTable_141fa1968;
    *(void**)p = vt;
    uint64 zero = *(uint64*)p ^ (uint64)vt;   // provably zero at runtime; forces xor eax,eax
    p[0x34] &= 0xfd;
    *(uint64*)(p + 0x328) = zero;
    return p;
}
