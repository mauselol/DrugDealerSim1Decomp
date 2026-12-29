// address: 0x140460340
// name: AShiroActor_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_0x141fa8320 = 0x141fa8320
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_0x141fa8320[];

void* AShiroActor_Constructor(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    *(void**)this_ptr = (void*)VTable_0x141fa8320;
    uint8* bytes = (uint8*)this_ptr;
    *(int32*)(bytes + 0x328) = 0;
    bytes[0x34] |= 2;
    *(void**)(bytes + 0x330) = nullptr;
    *(void**)(bytes + 0x338) = nullptr;
    return this_ptr;
}
