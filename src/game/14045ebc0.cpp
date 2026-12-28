// address: 0x14045ebc0
// name: Unknown_14045ebc0
// A constructor: base constructor 0x141174200, bit 2 of the byte at +0x34, pointer 0x141fa1968
// at [this], then default values at +0x328..+0x33c. No name string, so the class is unknown.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* VTable_141fa1968[];

void* Unknown_14045ebc0(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = VTable_141fa1968;
    *(float*)(bytes + 0x328) = 110000.0f;
    bytes[0x32c] = 0;
    *(float*)(bytes + 0x330) = 2000.0f;
    *(float*)(bytes + 0x334) = 0.05f;
    *(float*)(bytes + 0x338) = 23.5f;
    *(float*)(bytes + 0x33c) = 1.0f;
    return this_ptr;
}
