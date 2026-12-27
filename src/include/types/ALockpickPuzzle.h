#pragma once
// Known fields of ALockpickPuzzle (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ALockpickPuzzle {
public:
    uint8 unknown_000[0x328];
    int32 difficultyLevel;                                      // 0x328
    float BobbyPinStartAngle;                                   // 0x32c
    float ScrewDriverStartAngle;                                // 0x330
    float baseScrewDriverSpeed;                                 // 0x334
    float baseShakeDamageFactor;                                // 0x338
    uint8 unknown_33c[0x8];
    float targetedBobbyPinAngle;                                // 0x344
    float targetedScrewDriverAngle;                             // 0x348
    float bobbyPinAngle;                                        // 0x34c
    float currentScrewDriverAngle;                              // 0x350
    uint8 unknown_354[0x4];
    float bobbyPinHealth;                                       // 0x358
    uint8 unknown_35c[0xc];
    bool boobyPinBroke;                                         // 0x368
    bool isUnlocked;                                            // 0x369
    uint8 unknown_36a[0x1];
    bool printLogToOutput;                                      // 0x36b
    uint8 unknown_36c[0x4];
    TArray<float> dfcRangeMin;                                  // 0x370
    TArray<float> dfcRangeMax;                                  // 0x380
    uint8 unknown_390[0x20];
    TArray<float> difficultyAngleMargins;                       // 0x3b0
    TArray<float> difficultyRotationMarginBefore;               // 0x3c0
    TArray<float> difficultyRotationMarginAfter;                // 0x3d0
    TArray<float> difficultyTimeMargins;                        // 0x3e0
    uint8 unknown_3f0[0x20];
    TArray<float> difficultyUnlockingTimes;                     // 0x410
    TArray<float> difficultyHealthDrops;                        // 0x420
    uint8 unknown_430[0x68];

#include "methods/ALockpickPuzzle.h"
};

static_assert(offsetof(ALockpickPuzzle, difficultyLevel) == 0x328, "layout");
static_assert(offsetof(ALockpickPuzzle, BobbyPinStartAngle) == 0x32c, "layout");
static_assert(offsetof(ALockpickPuzzle, ScrewDriverStartAngle) == 0x330, "layout");
static_assert(offsetof(ALockpickPuzzle, baseScrewDriverSpeed) == 0x334, "layout");
static_assert(offsetof(ALockpickPuzzle, baseShakeDamageFactor) == 0x338, "layout");
static_assert(offsetof(ALockpickPuzzle, targetedBobbyPinAngle) == 0x344, "layout");
static_assert(offsetof(ALockpickPuzzle, targetedScrewDriverAngle) == 0x348, "layout");
static_assert(offsetof(ALockpickPuzzle, bobbyPinAngle) == 0x34c, "layout");
static_assert(offsetof(ALockpickPuzzle, currentScrewDriverAngle) == 0x350, "layout");
static_assert(offsetof(ALockpickPuzzle, bobbyPinHealth) == 0x358, "layout");
static_assert(offsetof(ALockpickPuzzle, boobyPinBroke) == 0x368, "layout");
static_assert(offsetof(ALockpickPuzzle, isUnlocked) == 0x369, "layout");
static_assert(offsetof(ALockpickPuzzle, printLogToOutput) == 0x36b, "layout");
static_assert(offsetof(ALockpickPuzzle, dfcRangeMin) == 0x370, "layout");
static_assert(offsetof(ALockpickPuzzle, dfcRangeMax) == 0x380, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyAngleMargins) == 0x3b0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyRotationMarginBefore) == 0x3c0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyRotationMarginAfter) == 0x3d0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyTimeMargins) == 0x3e0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyUnlockingTimes) == 0x410, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyHealthDrops) == 0x420, "layout");
static_assert(sizeof(ALockpickPuzzle) == 0x498, "layout");
