// address: 0x140485c20
// name: ALockpickPuzzle::PushMouseInput
#include "types/ALockpickPuzzle.h"

void ALockpickPuzzle::PushMouseInput(float delta)
{
    if (boobyPinBroke)
        return;
    if (flag43d)
        return;
    if (isUnlocked)
        return;
    float newAngle = delta + bobbyPinAngle;
    bobbyPinAngle = newAngle;
    if (newAngle > 180.0f)
    {
        bobbyPinAngle = 180.0f;
        return;
    }
    if (newAngle < 0.0f)
        bobbyPinAngle = 0.0f;
}
