// address: 0x140461f10
// name: Unknown_140461f10
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void Unknown_141174200(void* self);
extern uint64 VTable_141fa1968;

void* Unknown_140461f10(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] |= 2;
    *(void**)p = (void*)&VTable_141fa1968;
    *(int64*)(p + 0x328) = -1;
    *(int64*)(p + 0x330) = 0;
    *(uint16*)(p + 0x338) = 1;
    return p;
}
