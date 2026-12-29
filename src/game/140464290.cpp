// address: 0x140464290
// name: UAirComponent_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;

void* UAirComponent_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    *(float*)(p + 0xf0) = 10.0f;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    *(int32*)(p + 0x100) = 0;
    *(int32*)(p + 0x104) = 0;
    *(float*)(p + 0xf4) = 5.0f;
    *(float*)(p + 0xf8) = 15.0f;
    *(int32*)(p + 0xfc) = 0;
    p[0x3c] &= 0xfd;
    return p;
}
