// address: 0x14048b070
// name: ALockpickPuzzle::ResetPuzzle
// uses: __imp_rand = 0x141ea38b0
#include "types/ALockpickPuzzle.h"

extern "C" __declspec(dllimport) int32 rand();

static inline float RandRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * (1.0f / 32767.0f));
}

void ALockpickPuzzle::ResetPuzzle(bool generateNew)
{
    if (generateNew == true)
    {
        targetedBobbyPinAngle = RandRange(dfcRangeMin.Data[difficultyLevel], dfcRangeMax.Data[difficultyLevel]);
        targetedScrewDriverAngle = RandRange(screwDriverRangeMin.Data[difficultyLevel],
                                             screwDriverRangeMax.Data[difficultyLevel]);
        hasReset = false;
    }

    elapsedTime = 0.0f;
    tempTimer = 0.0f;
    currentTime = 0.0f;
    bobbyPinAngle = 0.0f;
    screwDriverAngle = ScrewDriverStartAngle;
    bobbyPinHealth = 100.0f;

    float margin = difficultyAngleMargins.Data[difficultyLevel];
    maxFailAngle = margin * margin + targetedBobbyPinAngle;
    if (maxFailAngle >= 360.0f)
        maxFailAngle = 360.0f;

    flag43c = false;
    flag43d = false;
    boobyPinBroke = false;
    isUnlocked = false;
    flag43f = false;
    flag440 = false;
    flag43e = false;
}
