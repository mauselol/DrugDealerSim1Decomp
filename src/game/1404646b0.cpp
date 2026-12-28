// address: 0x1404646b0
// name: Unknown_1404646b0
// A constructor of an unnamed class (vtables 0x141fa1f60 and 0x141fa2318), like Unknown_1404641e0.
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;

void* Unknown_1404646b0(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] &= ~2;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    p[0xf8] = 0;
    *(float*)(p + 0x100) = 1.0f;
    *(float*)(p + 0x104) = 0.5f;
    *(float*)(p + 0x108) = 0.5f;
    *(int32*)(p + 0x10c) = 0;
    *(int32*)(p + 0x110) = 0;
    *(float*)(p + 0x114) = 1.0f;
    *(float*)(p + 0x118) = 0.5f;
    *(float*)(p + 0x11c) = 2.0f;
    *(uint64*)(p + 0x120) = 0x41400000; // 12.0f, then 0
    *(int32*)(p + 0xf0) = 1;
    *(int32*)(p + 0xf4) = 20;
    return p;
}
