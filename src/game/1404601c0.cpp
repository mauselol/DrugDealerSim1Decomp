// address: 0x1404601c0
// name: Unknown_1404601c0
// Another constructor of the same unnamed class as Unknown_140462230 (same vtable
// 0x141fa1968): base constructor Unknown_141174200, bit 2 of the byte at +0x34,
// install the vtable, then the word at +0x328 = 1 and the dword at +0x338 = 0.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_141fa1968[];

void* Unknown_1404601c0(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = (void*)VTable_141fa1968;
    void* result = this_ptr;
    *(uint16*)(bytes + 0x328) = 1;
    *(uint32*)(bytes + 0x338) = 0;
    return result;
}
