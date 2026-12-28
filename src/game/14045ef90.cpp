// address: 0x14045ef90
// name: Unknown_14045ef90
// Same shape as Unknown_140462230: base constructor 0x141174200, bit 2 of the byte at +0x34,
// install vtable 0x141fa42c8 at [this], then clear the dword at +0x32c. A different vtable
// (0x141fa42c8 vs 0x141fa1968) and a dword clear instead of a byte set, so a different class
// constructor; neither vtable is referenced by name anywhere, so the class is unknown and
// the name stays Unknown_.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_0x141fa42c8 = 0x141fa42c8
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_0x141fa42c8[];

void* Unknown_14045ef90(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = (void*)VTable_0x141fa42c8;
    *(uint32*)(bytes + 0x32c) = 0;
    return this_ptr;
}
