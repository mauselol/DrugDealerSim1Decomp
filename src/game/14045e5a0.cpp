// address: 0x14045e5a0
// name: AActionableActor_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];

void* AActionableActor_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    *(void**)p = VTable_141fa1968;
    *(int32*)(p + 0x328) = 0;
    *(int32*)(p + 0x32c) = 0;
    p[0x34] &= 0xfd;
    return p;
}
