// address: 0x14047b5f0
// name: UEB_Spirit_InitAsFactor
// The native tables also use this implementation for UEB_Spirit::InitAsMinClamp.
#include "core.h"

// Zeroes the three qwords at 0x100, 0x108 and 0x110 of the object.
void UEB_Spirit_InitAsFactor(void* obj)
{
    *(uint64*)((uint8*)obj + 0x100) = 0;
    *(uint64*)((uint8*)obj + 0x108) = 0;
    *(uint64*)((uint8*)obj + 0x110) = 0;
}
