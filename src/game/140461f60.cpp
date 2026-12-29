// address: 0x140461f60
// name: ATimeProfile_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa52b0 = 0x141fa52b0
#include "core.h"

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa52b0;

void* ATimeProfile_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    *(void**)p = (void*)&VTable_141fa52b0;
    *(uint64*)(p + 0x330) = 9;
    *(int32*)(p + 0x328) = 0;
    *(int32*)(p + 0x32c) = 0;
    *(int32*)(p + 0x338) = 0;
    p[0x340] = 0;
    *(int32*)(p + 0x344) = 0;
    *(int32*)(p + 0x348) = 0;
    *(int32*)(p + 0x34c) = 0;
    *(int32*)(p + 0x350) = 0;
    *(int32*)(p + 0x354) = 0;
    *(float*)(p + 0x33c) = 12.0f;
    p[0x34] |= 2;
    return p;
}
