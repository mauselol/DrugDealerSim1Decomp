// address: 0x140468150
// name: UAbsorbedSubstance_DeletingDestructor
// uses: Unknown_14072e540 = 0x14072e540
// uses: FMemoryFree = 0x1404ec100
// Several classes share this vtable entry.
#include "core.h"

void Unknown_14072e540(void* ptr);
void FMemoryFree(void* ptr);

void* UAbsorbedSubstance_DeletingDestructor(void* ptr, uint32 freeIt)
{
    Unknown_14072e540(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
