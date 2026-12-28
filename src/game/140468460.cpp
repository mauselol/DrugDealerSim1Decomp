// address: 0x140468460
// name: ALockpickPuzzle::ActionButtonReleased
// uses: ALockpickPuzzle::EndTakingDamage = 0x1404a3040
// uses: ALockpickPuzzle::UnlockedDone = 0x1404a32a0
#include "types/ALockpickPuzzle.h"

void ALockpickPuzzle::ActionButtonReleased()
{
    if (isTakingDamage == true)
    {
        isTakingDamage = false;
        EndTakingDamage();
    }
    flag36a = false;

    if (flag43d == true)
    {
        flag43d = false;
        if (!isUnlocked)
        {
            float angle = bobbyPinAngle;
            float margin = difficultyAngleMargins.Data[difficultyLevel];
            if (angle >= targetedBobbyPinAngle - margin && angle <= targetedBobbyPinAngle + margin
                && screwDriverAngle >= 89.5f)
            {
                screwDriverAngle = 90.0f;
                if (bobbyPinHealth > 0.0f)
                {
                    isUnlocked = true;
                    flag440 = true;
                    UnlockedDone();
                    return;
                }
            }
        }
        releaseScrewDriverAngle = screwDriverAngle;
        flag43c = false;
        unknown_470 = 0.0f;
    }
    else
    {
        ++extraReleaseCount;
    }
}
