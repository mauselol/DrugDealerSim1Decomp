// address: 0x140464760
// name: UEB_BodyHealth_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;

void* UEB_BodyHealth_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] &= 0xfd;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    p[0xf8] = 0;
    *(int32*)(p + 0xf0) = 2;
    *(int32*)(p + 0xf4) = 0x14;
    *(int32*)(p + 0x100) = 0;
    *(int32*)(p + 0x104) = 0;
    *(int32*)(p + 0x108) = 0;
    *(int32*)(p + 0x10c) = 0;
    *(int32*)(p + 0x110) = 0;
    *(int32*)(p + 0x114) = 0;
    *(int32*)(p + 0x118) = 0;
    *(int32*)(p + 0x11c) = 0;
    return p;
}
