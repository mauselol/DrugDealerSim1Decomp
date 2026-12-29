// address: 0x140465240
// name: UNextSingletonLibrary_Constructor
// uses: Unknown_14122cf60 = 0x14122cf60
// uses: VTable_0x141fa80e8 = 0x141fa80e8
#include "core.h"

void* Unknown_14122cf60(void* this_ptr);
extern void* const VTable_0x141fa80e8[];

void* UNextSingletonLibrary_Constructor(void* this_ptr)
{
    Unknown_14122cf60(this_ptr);
    *(void**)this_ptr = (void*)VTable_0x141fa80e8;
    return this_ptr;
}
