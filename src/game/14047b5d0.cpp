// address: 0x14047b5d0
// name: Unknown_14047b5d0
#include "core.h"

// No name is known for this function and its only caller is a glue function
// (0x1404a4020) with no class identity, so its class cannot be determined; it
// is kept as Unknown_<address>. The stores at +0x100/+0x104/+0x10c are bare
// offsets (those offsets happen to match UAbsorbedSubstanceComp fields, but
// there is no caller confirming the class, so it is not named after one).
void Unknown_14047b5d0(void* context)
{
    uint8* p = static_cast<uint8*>(context);
    *(float*)(p + 0x100) = 1.0f;
    *(int32*)(p + 0x10c) = 0;
    *(int32*)(p + 0x110) = 0;
    *(float*)(p + 0x104) = 1.0f;
    *(int32*)(p + 0x108) = 0;
}
