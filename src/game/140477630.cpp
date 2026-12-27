// address: 0x140477630
// name: ALockpickPuzzle::GetCurrentResistance
// uses: LockpickRangeFactor = 0x140483820
#include "types/ALockpickPuzzle.h"

float LockpickRangeFactor(float minAngle, float targetAngle, float maxAngle, float currentAngle, float randomFactor);

float ALockpickPuzzle::GetCurrentResistance()
{
    float margin = difficultyAngleMargins.Data[difficultyLevel];
    if (bobbyPinAngle >= targetedBobbyPinAngle - margin && !(bobbyPinAngle > targetedBobbyPinAngle + margin))
        return 0.0f;

    float minAngle = targetedBobbyPinAngle - difficultyRotationMarginBefore.Data[difficultyLevel];
    if (bobbyPinAngle >= minAngle)
    {
        float maxAngle = targetedBobbyPinAngle + difficultyRotationMarginAfter.Data[difficultyLevel];
        if (!(bobbyPinAngle > maxAngle))
            return 1.0f - LockpickRangeFactor(minAngle, targetedBobbyPinAngle, maxAngle, bobbyPinAngle, 0.0f);
    }

    return 1.0f;
}
