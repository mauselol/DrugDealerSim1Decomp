// address: 0x140469860
// name: ALockpickPuzzle::BeginPlay
// uses: Unknown_141178e40 = 0x141178e40
// uses: __imp_rand = 0x141ea38b0
#include "types/ALockpickPuzzle.h"

void Unknown_141178e40(void* self);
extern "C" __declspec(dllimport) int32 rand();

static inline float RandRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * (1.0f / 32767.0f));
}

void ALockpickPuzzle::BeginPlay()
{
    Unknown_141178e40(this);

    targetedBobbyPinAngle = RandRange(dfcRangeMin.Data[difficultyLevel], dfcRangeMax.Data[difficultyLevel]);
    targetedScrewDriverAngle = RandRange(screwDriverRangeMin.Data[difficultyLevel],
                                         screwDriverRangeMax.Data[difficultyLevel]);
    hasReset = false;
    bobbyPinHealth = 100.0f;
    elapsedTime = 0.0f;
    tempTimer = 0.0f;
    currentTime = 0.0f;
    bobbyPinAngle = 0.0f;
    screwDriverAngle = ScrewDriverStartAngle;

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
