// address: 0x140463530
// name: Unknown_140463530
// A constructor of an unnamed class (vtable 0x141fa1968), like Unknown_14045eb70.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_141fa1968[];

void* Unknown_140463530(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    *(void**)this_ptr = (void*)VTable_141fa1968;
    *(float*)(bytes + 0x32c) = 15.0f;
    *(float*)(bytes + 0x330) = 0.0f;
    bytes[0x34] |= 2;
    *(float*)(bytes + 0x328) = 0.0f;
    *(float*)(bytes + 0x340) = 0.0f;
    *(float*)(bytes + 0x334) = 0.1f;
    *(uint64*)(bytes + 0x338) = 0x41000000; // 8.0f, then 0
    *(float*)(bytes + 0x344) = -1.0f;
    *(float*)(bytes + 0x348) = 23.5f;
    *(float*)(bytes + 0x34c) = 1.0f;
    return this_ptr;
}
