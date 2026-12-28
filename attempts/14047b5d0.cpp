// address: 0x14047b5d0
// name: Unknown_14047b5d0
// attempt: 6 of 31 bytes right, 3 of 5 instructions match
#include "core.h"

// No name is known for this function and its only caller is a glue function
// (0x1404a4020) with no class identity, so its class cannot be determined; it
// is kept as Unknown_<address>. The stores at +0x100/+0x104/+0x10c are bare
// offsets (those offsets happen to match UAbsorbedSubstanceComp fields, but
// there is no caller confirming the class, so it is not named after one).
void Unknown_14047b5d0(void* context)
{
    volatile uint64 zero = 0;
    *(float*)(static_cast<uint8*>(context) + 0x100) = 1.0f;
    *(uint64*)(static_cast<uint8*>(context) + 0x10c) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x104) = 0x3f800000ull;
}
