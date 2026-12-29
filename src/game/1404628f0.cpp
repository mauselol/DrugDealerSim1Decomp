// address: 0x1404628f0
// name: AWorldPhysicsConsts_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];

void* AWorldPhysicsConsts_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] |= 2;
    *(void**)p = VTable_141fa1968;
    return p;
}
