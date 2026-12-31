// address: 0x14045f8f0
// name: ALockpickPuzzle_Constructor
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa7498 = 0x141fa7498
#include "types/ALockpickPuzzle.h"

void* Unknown_141174200(void* self);
extern char VTable_141fa7498;
void TArrayFloatResizeGrow(void* arr, int32 prevNum);

// Unreal's own constructor of TArray, which the compiler inlined here.
static inline void ConstructArray(TArray<float>& list)
{
    list.Data = nullptr;
    list.Num = 0;
    list.Max = 0;
}

static inline void Add(TArray<float>& list, float value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

ALockpickPuzzle* ALockpickPuzzle_Constructor(ALockpickPuzzle* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa7498;

    self->difficultyLevel = 0;
    self->BobbyPinStartAngle = 0.0f;
    self->ScrewDriverStartAngle = 0.0f;
    self->baseScrewDriverSpeed = 90.0f;
    self->baseShakeDamageFactor = 0.75f;
    self->isTakingDamage = false;
    self->hasReset = false;
    self->unknown_340 = -1.0f;
    self->targetedBobbyPinAngle = 0.0f;
    self->targetedScrewDriverAngle = 0.0f;
    self->bobbyPinAngle = 0.0f;
    self->screwDriverAngle = 0.0f;
    self->maxFailAngle = 0.0f;
    self->bobbyPinHealth = 100.0f;
    self->unknown_35c = 0;
    self->unknown_360 = 0;
    self->unknown_364 = 0;
    self->boobyPinBroke = false;
    self->isUnlocked = false;
    self->flag36a = false;
    self->printLogToOutput = false;
    ConstructArray(self->dfcRangeMin);
    ConstructArray(self->dfcRangeMax);
    ConstructArray(self->screwDriverRangeMin);
    ConstructArray(self->screwDriverRangeMax);
    ConstructArray(self->difficultyAngleMargins);
    ConstructArray(self->difficultyRotationMarginBefore);
    ConstructArray(self->difficultyRotationMarginAfter);
    ConstructArray(self->difficultyTimeMargins);
    ConstructArray(self->difficultyScrewDriverFactorA);
    ConstructArray(self->difficultyScrewDriverFactorB);
    ConstructArray(self->difficultyUnlockingTimes);
    ConstructArray(self->difficultyHealthDrops);
    self->currentTime = 0.0f;
    self->elapsedTime = 0.0f;
    self->tempTimer = 0.0f;
    self->flag43c = false;
    self->flag43d = false;
    self->flag43e = false;
    self->flag43f = false;
    self->flag440 = false;
    self->flag441 = false;
    self->unknown_442 = false;
    self->unknown_444 = 0;
    self->shakeTimer = 0.0f;
    self->shakeDuration = 0.0f;
    self->shakeAmplitude = 0.0f;
    self->unknown_454 = 0.0f;
    self->unknown_458 = false;
    self->unknown_45c = 6;
    self->shakeDurationBase = 30.0f;
    self->shakeAmplitudeBase = 2.5f;
    self->releaseDelay = 0.3f;
    self->releaseDuration = 0.0f;
    self->unknown_470 = 0.0f;
    self->releaseScrewDriverAngle = 0.0f;
    self->unknown_478 = -1.0f;
    self->flag47c = false;
    self->extraReleaseCount = 0;
    self->unknown_484 = 0;
    self->unknown_488 = 0;
    self->unknown_48c = 0;
    self->resistanceAngle = 0.0f;

    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->tickFlags |= 2;

    Add(self->dfcRangeMin, 30.0f);
    Add(self->dfcRangeMax, 150.0f);
    Add(self->dfcRangeMin, 30.0f);
    Add(self->dfcRangeMax, 150.0f);
    Add(self->dfcRangeMin, 30.0f);
    Add(self->dfcRangeMax, 150.0f);

    Add(self->screwDriverRangeMin, 30.0f);
    Add(self->screwDriverRangeMax, 90.0f);
    Add(self->screwDriverRangeMin, 45.0f);
    Add(self->screwDriverRangeMax, 135.0f);
    Add(self->screwDriverRangeMin, 45.0f);
    Add(self->screwDriverRangeMax, 180.0f);

    Add(self->difficultyAngleMargins, 3.5f);
    Add(self->difficultyAngleMargins, 1.6f);
    Add(self->difficultyAngleMargins, 0.8f);

    Add(self->difficultyRotationMarginBefore, 40.0f);
    Add(self->difficultyRotationMarginBefore, 30.0f);
    Add(self->difficultyRotationMarginBefore, 20.0f);

    Add(self->difficultyRotationMarginAfter, 40.0f);
    Add(self->difficultyRotationMarginAfter, 30.0f);
    Add(self->difficultyRotationMarginAfter, 20.0f);

    Add(self->difficultyTimeMargins, 0.5f);
    Add(self->difficultyTimeMargins, 0.35f);
    Add(self->difficultyTimeMargins, 0.2f);

    Add(self->difficultyScrewDriverFactorA, 0.3f);
    Add(self->difficultyScrewDriverFactorA, 0.2f);
    Add(self->difficultyScrewDriverFactorA, 0.1f);

    Add(self->difficultyScrewDriverFactorB, 0.15f);
    Add(self->difficultyScrewDriverFactorB, 0.1f);
    Add(self->difficultyScrewDriverFactorB, 0.05f);

    Add(self->difficultyUnlockingTimes, 2.0f);
    Add(self->difficultyUnlockingTimes, 2.0f);
    Add(self->difficultyUnlockingTimes, 2.0f);

    Add(self->difficultyHealthDrops, 12.0f);
    Add(self->difficultyHealthDrops, 15.0f);
    Add(self->difficultyHealthDrops, 18.0f);

    return self;
}
