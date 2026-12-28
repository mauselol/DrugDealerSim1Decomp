// address: 0x14047b530
// name: Unknown_14047b530
#include "core.h"

// No name is known for this function and its only caller is a glue function
// (0x1404a3fc0) with no class identity, so its class cannot be determined; it
// is kept as Unknown_<address>. The stores at +0x100/+0x108/+0x110/+0x118 are
// bare offsets (those offsets match UAbsorbedSubstanceComp float factors, but
// there is no caller confirming the class, so it is not named after one).
void Unknown_14047b530(void* context)
{
    uint64 zero = 0;
    *(uint64*)(static_cast<uint8*>(context) + 0x100) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x108) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x110) = zero;
    *(uint64*)(static_cast<uint8*>(context) + 0x118) = zero;
}
