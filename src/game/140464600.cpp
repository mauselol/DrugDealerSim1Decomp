// address: 0x140464600
// name: UDayConditionsLoggerComponent_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa58a8 = 0x141fa58a8
// uses: VTable_141fa5c60 = 0x141fa5c60
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa58a8;
extern uint64 VTable_141fa5c60;

void* UDayConditionsLoggerComponent_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    *(void**)p = (void*)&VTable_141fa58a8;
    *(void**)(p + 0x28) = (void*)&VTable_141fa5c60;
    *(int32*)(p + 0x100) = -1;
    *(uint64*)(p + 0xf0) = 0;
    *(uint64*)(p + 0xf8) = 0;
    p[0x3c] |= 2;
    return p;
}
