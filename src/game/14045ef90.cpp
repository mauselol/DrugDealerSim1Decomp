// address: 0x14045ef90
// name: ACepSaveTester_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_0x141fa42c8 = 0x141fa42c8
#include "core.h"

void* Unknown_141174200(void* this_ptr);
extern void* const VTable_0x141fa42c8[];

void* ACepSaveTester_Constructor(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    uint8* bytes = (uint8*)this_ptr;
    bytes[0x34] |= 2;
    *(void**)this_ptr = (void*)VTable_0x141fa42c8;
    *(uint32*)(bytes + 0x32c) = 0;
    return this_ptr;
}
