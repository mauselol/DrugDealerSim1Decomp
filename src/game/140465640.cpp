// address: 0x140465640
// name: USeasonAstralComponent_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;

void* USeasonAstralComponent_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] &= 0xfd;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    *(float*)(p + 0xf8) = 66.5f;
    *(float*)(p + 0xfc) = 1.0f;
    *(float*)(p + 0x100) = 12.0f;
    *(float*)(p + 0x104) = 15.0f;
    return p;
}
