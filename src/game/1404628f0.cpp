// address: 0x1404628f0
// name: Unknown_1404628f0
// No known name and no clue which class this constructor belongs to: it calls Unknown_141174200(this),
// writes the vtable at 0x141fa1968 into [this], sets byte [this+0x34] |= 2, and returns this.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void Unknown_141174200(void* self);
extern uint64 VTable_141fa1968;

void* Unknown_1404628f0(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] |= 2;
    *(void**)p = (void*)&VTable_141fa1968;
    return p;
}
