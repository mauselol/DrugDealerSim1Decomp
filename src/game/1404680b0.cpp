// address: 0x1404680b0
// name: AWorldTimeAndConditions_DeletingDestructor
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void Unknown_1402b1ce0(void* self);
void FMemoryFree(void* ptr);

void* AWorldTimeAndConditions_DeletingDestructor(uint8* self, uint32 flags)
{
    // The class is unknown, so these are bare offsets of its arrays.
    if (*(void**)(self + 0x4d8)) FMemoryFree(*(void**)(self + 0x4d8));
    if (*(void**)(self + 0x4c8)) FMemoryFree(*(void**)(self + 0x4c8));
    if (*(void**)(self + 0x438)) FMemoryFree(*(void**)(self + 0x438));
    if (*(void**)(self + 0x428)) FMemoryFree(*(void**)(self + 0x428));
    if (*(void**)(self + 0x418)) FMemoryFree(*(void**)(self + 0x418));
    if (*(void**)(self + 0x408)) FMemoryFree(*(void**)(self + 0x408));
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
