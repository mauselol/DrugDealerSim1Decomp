// address: 0x140460340
// name: Unknown_140460340
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa8320 = 0x141fa8320
#include "core.h"

void Unknown_141174200(void* self);
extern uint64 VTable_141fa8320;

void* Unknown_140460340(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    *(void**)p = (void*)&VTable_141fa8320;
    *(int32*)(p + 0x328) = 0;
    *(uint64*)(p + 0x330) = 0;
    *(uint64*)(p + 0x338) = 0;
    p[0x34] |= 2;
    return p;
}
