// address: 0x140465240
// name: Unknown_140465240
// A constructor: the game calls it on a fresh instance (rcx = this). It runs the base
// constructor 0x14122cf60 first, then installs its own vtable at [this] and returns this.
// The class is unknown: vtable 0x141fa80e8 (and its base's 0x141f068a8) are never referenced
// by name anywhere, so there is no types/ class to put it in - hence the Unknown_ name.
// uses: Unknown_14122cf60 = 0x14122cf60
// uses: VTable_0x141fa80e8 = 0x141fa80e8
#include "core.h"

void* Unknown_14122cf60(void* this_ptr);
extern void* const VTable_0x141fa80e8[];

void* Unknown_140465240(void* this_ptr)
{
    Unknown_14122cf60(this_ptr);
    *(void**)this_ptr = (void*)VTable_0x141fa80e8;
    return this_ptr;
}
