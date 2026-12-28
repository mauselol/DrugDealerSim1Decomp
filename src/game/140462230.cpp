// address: 0x140462230
// name: Unknown_140462230
// A constructor: the base constructor 0x141174200 runs first, then bit 2 of the byte at
// +0x34 is set, the vtable at 0x141fa1968 is installed at [this], and the byte at +0x328 is
// set to 1. The class is unknown: vtable 0x141fa1968 is never referenced by name anywhere,
// and the +0x34/+0x328 writes are byte writes inside larger known fields of unrelated
// classes, so there is no types/ class to put it in - hence the Unknown_ name.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_141fa1968[];

void* Unknown_140462230(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = (void*)VTable_141fa1968;
    bytes[0x328] = 1;
    return this_ptr;
}
