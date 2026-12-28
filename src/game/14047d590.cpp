// address: 0x14047d590
// name: ALockpickPuzzle::IsBobbyPinInUnlockZone
#include "types/ALockpickPuzzle.h"

bool ALockpickPuzzle::IsBobbyPinInUnlockZone()
{
    float angle = bobbyPinAngle;
    float margin = difficultyAngleMargins.Data[difficultyLevel];
    if (!(angle < targetedBobbyPinAngle - margin))
    {
        if (targetedBobbyPinAngle + margin >= angle)
        {
            return true;
        }
    }
    return false;
}
