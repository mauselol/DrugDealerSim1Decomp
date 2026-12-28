// address: 0x14047b5f0
// name: Unknown_14047b5f0
#include "core.h"

// Zeroes the three qwords at 0x100, 0x108 and 0x110 of the object.
// Kept as Unknown_14047b5f0: no caller names the class, and while UAbsorbedSubstanceComp
// has float fields at those exact offsets, nothing ties this function to that class,
// so bare offsets are used.
void Unknown_14047b5f0(void* obj)
{
    *(uint64*)((uint8*)obj + 0x100) = 0;
    *(uint64*)((uint8*)obj + 0x108) = 0;
    *(uint64*)((uint8*)obj + 0x110) = 0;
}
