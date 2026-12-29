// address: 0x140464220
// name: UAddictionComp_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa2940 = 0x141fa2940
// uses: VTable_141fa2cf8 = 0x141fa2cf8
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa2940;
extern uint64 VTable_141fa2cf8;

void* UAddictionComp_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0xf0] = 1;
    *(void**)p = (void*)&VTable_141fa2940;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2cf8;
    *(int32*)(p + 0xf8) = 0;
    *(int32*)(p + 0xfc) = 0;
    *(int32*)(p + 0x100) = 0;
    *(int32*)(p + 0x104) = 0;
    *(int32*)(p + 0x108) = 2;
    *(int32*)(p + 0x10c) = 6;
    p[0x3c] &= 0xfd;
    return p;
}
