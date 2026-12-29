// address: 0x1404601c0
// name: ANextSingletonWorldHelper_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* VTable_141fa1968[];

void* ANextSingletonWorldHelper_Constructor(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = VTable_141fa1968;
    void* result = this_ptr;
    *(uint16*)(bytes + 0x328) = 1;
    *(uint32*)(bytes + 0x338) = 0;
    return result;
}
