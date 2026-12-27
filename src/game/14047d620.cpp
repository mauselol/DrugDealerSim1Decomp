// address: 0x14047d620
// name: ALockpickPuzzle::IsScrewDriverInUnlockZone
#include "types/ALockpickPuzzle.h"

bool ALockpickPuzzle::IsScrewDriverInUnlockZone()
{
    if (screwDriverAngle >= 89.5f)
    {
        screwDriverAngle = 90.0f;
        return true;
    }
    return false;
}
