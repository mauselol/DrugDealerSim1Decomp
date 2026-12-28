// address: 0x14045efc0
// name: Unknown_14045efc0
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa5c90 = 0x141fa5c90
#include "core.h"

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa5c90;

// Constructor of an unnamed class, so its fields are bare offsets.
void* Unknown_14045efc0(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    *(void**)p = (void*)&VTable_141fa5c90;
    *(int32*)(p + 0x328) = 0x30;
    *(uint64*)(p + 0x330) = 0;
    p[0x34] |= 2;
    *(uint64*)(p + 0x338) = 0;
    *(uint64*)(p + 0x340) = 0;
    *(uint64*)(p + 0x348) = 0;
    *(uint8*)(p + 0x350) = 0;
    *(uint64*)(p + 0x358) = 0;
    *(int32*)(p + 0x360) = 0;
    *(uint64*)(p + 0x368) = 0;
    *(uint64*)(p + 0x370) = 0;
    *(uint64*)(p + 0x378) = 0;
    *(uint64*)(p + 0x380) = 0;
    *(uint64*)(p + 0x388) = 0;
    *(uint64*)(p + 0x390) = 0;
    *(uint64*)(p + 0x398) = 0;
    *(uint64*)(p + 0x3a0) = 0;
    *(uint64*)(p + 0x3a8) = 0;
    *(uint64*)(p + 0x3b0) = 0;
    *(uint64*)(p + 0x3b8) = 0;
    *(uint64*)(p + 0x3c0) = 0;
    *(int32*)(p + 0x3c8) = 0;
    *(uint64*)(p + 0x3d0) = 0;
    *(uint64*)(p + 0x3d8) = 0;
    *(uint64*)(p + 0x3e0) = 0;
    *(uint64*)(p + 0x3e8) = 0;
    *(uint64*)(p + 0x3f0) = 0;
    *(uint64*)(p + 0x3f8) = 0;
    *(uint64*)(p + 0x400) = 0;
    *(uint64*)(p + 0x408) = 0;
    *(uint64*)(p + 0x410) = 0;
    *(uint64*)(p + 0x418) = 0;
    *(int32*)(p + 0x420) = 0;
    *(uint8*)(p + 0x424) = 0;
    *(uint64*)(p + 0x458) = 0;
    return self;
}
