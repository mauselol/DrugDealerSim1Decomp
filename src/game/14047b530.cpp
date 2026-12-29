// address: 0x14047b530
// name: UEB_BodyHealth_InitAsFactor
// The native tables also use this implementation for UEB_BodyHealth::InitAsMinClamp.
#include "core.h"

void UEB_BodyHealth_InitAsFactor(void* context)
{
    uint64 zero = 0;
    *(uint64*)(static_cast<uint8*>(context) + 0x100) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x108) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x110) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x118) = zero;
}
