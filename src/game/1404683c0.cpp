// address: 0x1404683c0
// name: ALockpickPuzzle::ActionButtonPressed
// uses: ALockpickPuzzle::GetCurrentResistance = 0x140477630
// uses: ALockpickPuzzle::RandomizeShake = 0x1404853d0
#include "types/ALockpickPuzzle.h"

void ALockpickPuzzle::ActionButtonPressed()
{
    if (flag440 || flag43d)
        return;
    if (GetCurrentResistance() >= 0.98f)
    {
        flag440 = true;
        flag441 = true;
        unknown_454 = 0;
        unknown_444 = unknown_45c;
        flag36a = true;
        RandomizeShake();
    }
    else
    {
        currentTime = tempTimer;
        flag43d = true;
        flag43e = false;
        flag43f = false;
        unknown_35c = 0;
        unknown_360 = 0;
        flag47c = false;
        isUnlocked = false;
        unknown_478 = -1.0f;
    }
}
