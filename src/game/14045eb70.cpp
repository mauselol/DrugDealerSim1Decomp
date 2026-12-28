// address: 0x14045eb70
// name: Unknown_14045eb70
// A constructor of an unnamed class (vtable 0x141fa1968): base constructor
// Unknown_141174200(this), install the vtable, set bit 2 of the byte at +0x34, write
// the four floats at +0x328..+0x334 and clear the qword at +0x338.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_141fa1968[];

void* Unknown_14045eb70(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    *(void**)this_ptr = (void*)VTable_141fa1968;
    *(float*)(bytes + 0x328) = 10.0f;
    *(float*)(bytes + 0x32c) = 5.0f;
    *(float*)(bytes + 0x330) = 15.0f;
    *(float*)(bytes + 0x334) = 0.0f;
    bytes[0x34] |= 2;
    *(uint64*)(bytes + 0x338) = 0;
    return this_ptr;
}
