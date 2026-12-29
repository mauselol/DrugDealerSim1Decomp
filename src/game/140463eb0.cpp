// address: 0x140463eb0
// name: UAbsorbedSubstance_Constructor
// uses: Unknown_14072dc20 = 0x14072dc20
// uses: VTable_141fa1730 = 0x141fa1730
#include "core.h"

void Unknown_14072dc20(void* this_ptr);
extern void* VTable_141fa1730[];
void* UAbsorbedSubstance_Constructor(void* this_ptr)
{
    Unknown_14072dc20(this_ptr);
    *(void**)this_ptr = VTable_141fa1730;
    uint8* bytes = (uint8*)this_ptr;
    uint64 zero = 0;
    *(uint64*)(bytes + 0x28) = zero;
    *(uint64*)(bytes + 0x30) = zero;
    *(uint64*)(bytes + 0x38) = zero;
    *(uint64*)(bytes + 0x40) = zero;
    *(uint64*)(bytes + 0x48) = zero;
    *(uint32*)(bytes + 0x50) = 0;
    *(uint16*)(bytes + 0x54) = 0;
    *(uint64*)(bytes + 0x88) = zero;
    *(uint32*)(bytes + 0x90) = 0;
    return this_ptr;
}
