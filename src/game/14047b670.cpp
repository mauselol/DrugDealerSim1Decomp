// address: 0x14047b670
// name: UEB_BrainFunctions::InitAsMaxClamp
// The game has no name for this address. It writes the same four fields that
// UEB_BrainFunctions::InitAsFactor (0x14047b550) and ::InitAsMinClamp (0x14047b800) touch -
// Mathematics, Navigation, Observation, Communication at 0x100..0x10c - but sets them to
// 1.0f, so it is most likely the max-clamp counterpart of InitAsMinClamp; the name is
// inferred, not from the game. Four floats exactly fill UEB_BrainFunctions (sizeof 0x110);
// UEB_BodyHealth's floats continue past 0x10c, so this is not that class.
#include "types/UEB_BrainFunctions.h"

void UEB_BrainFunctions::InitAsMaxClamp()
{
    Mathematics = 1.0f;
    Navigation = 1.0f;
    Observation = 1.0f;
    Communication = 1.0f;
}
