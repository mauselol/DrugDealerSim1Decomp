// address: 0x14045eea0
// name: Unknown_14045eea0
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa3cd0 = 0x141fa3cd0
#include "core.h"

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa3cd0;

void* Unknown_14045eea0(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    *(void**)p = (void*)&VTable_141fa3cd0;
    *(int32*)(p + 0x328) = 0;
    *(int32*)(p + 0x32c) = 0;
    *(int32*)(p + 0x330) = 0;
    *(int32*)(p + 0x334) = 0;
    p[0x34] &= 0xfd;
    return p;
}
