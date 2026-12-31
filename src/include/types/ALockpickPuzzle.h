#pragma once
// Known fields of ALockpickPuzzle (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ALockpickPuzzle {
public:
    uint8 unknown_000[0x34];
    uint8 tickFlags;                                            // 0x034, PrimaryActorTick of AActor
    uint8 unknown_035[0x2f3];
    int32 difficultyLevel;                                      // 0x328
    float BobbyPinStartAngle;                                   // 0x32c
    float ScrewDriverStartAngle;                                // 0x330
    float baseScrewDriverSpeed;                                 // 0x334
    float baseShakeDamageFactor;                                // 0x338
    bool isTakingDamage;                                        // 0x33c
    bool hasReset;                                              // 0x33d
    uint8 unknown_33e[0x2];
    float unknown_340;                                          // 0x340
    float targetedBobbyPinAngle;                                // 0x344
    float targetedScrewDriverAngle;                             // 0x348
    float bobbyPinAngle;                                        // 0x34c
    float screwDriverAngle;                                     // 0x350
    float maxFailAngle;                                         // 0x354
    float bobbyPinHealth;                                       // 0x358
    int32 unknown_35c;                                          // 0x35c
    int32 unknown_360;                                          // 0x360
    int32 unknown_364;                                          // 0x364
    bool boobyPinBroke;                                         // 0x368
    bool isUnlocked;                                            // 0x369
    bool flag36a;                                               // 0x36a
    bool printLogToOutput;                                      // 0x36b
    uint8 unknown_36c[0x4];
    TArray<float> dfcRangeMin;                                  // 0x370
    TArray<float> dfcRangeMax;                                  // 0x380
    TArray<float> screwDriverRangeMin;                          // 0x390
    TArray<float> screwDriverRangeMax;                          // 0x3a0
    TArray<float> difficultyAngleMargins;                       // 0x3b0
    TArray<float> difficultyRotationMarginBefore;               // 0x3c0
    TArray<float> difficultyRotationMarginAfter;                // 0x3d0
    TArray<float> difficultyTimeMargins;                        // 0x3e0
    TArray<float> difficultyScrewDriverFactorA;                 // 0x3f0
    TArray<float> difficultyScrewDriverFactorB;                 // 0x400
    TArray<float> difficultyUnlockingTimes;                     // 0x410
    TArray<float> difficultyHealthDrops;                        // 0x420
    float currentTime;                                          // 0x430
    float elapsedTime;                                          // 0x434
    float tempTimer;                                            // 0x438
    bool flag43c;                                               // 0x43c
    bool flag43d;                                               // 0x43d
    bool flag43e;                                               // 0x43e
    bool flag43f;                                               // 0x43f
    bool flag440;                                               // 0x440
    bool flag441;                                               // 0x441
    bool unknown_442;                                           // 0x442
    uint8 unknown_443;
    int32 unknown_444;                                          // 0x444
    float shakeTimer;                                           // 0x448
    float shakeDuration;                                        // 0x44c
    float shakeAmplitude;                                       // 0x450
    float unknown_454;                                          // 0x454
    bool unknown_458;                                           // 0x458
    uint8 unknown_459[0x3];
    int32 unknown_45c;                                          // 0x45c
    float shakeDurationBase;                                    // 0x460
    float shakeAmplitudeBase;                                   // 0x464
    float releaseDelay;
    float releaseDuration;
    float unknown_470;                                          // 0x470
    float releaseScrewDriverAngle;                              // 0x474
    float unknown_478;                                          // 0x478
    bool flag47c;                                               // 0x47c
    uint8 unknown_47d[0x3];
    int32 extraReleaseCount;                                    // 0x480
    int32 unknown_484;                                          // 0x484
    int32 unknown_488;                                          // 0x488
    int32 unknown_48c;                                          // 0x48c
    float resistanceAngle;
    uint8 unknown_494[4];

#include "methods/ALockpickPuzzle.h"
};

static_assert(offsetof(ALockpickPuzzle, tickFlags) == 0x34, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_340) == 0x340, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_364) == 0x364, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_442) == 0x442, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_484) == 0x484, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_488) == 0x488, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_48c) == 0x48c, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyLevel) == 0x328, "layout");
static_assert(offsetof(ALockpickPuzzle, BobbyPinStartAngle) == 0x32c, "layout");
static_assert(offsetof(ALockpickPuzzle, ScrewDriverStartAngle) == 0x330, "layout");
static_assert(offsetof(ALockpickPuzzle, baseScrewDriverSpeed) == 0x334, "layout");
static_assert(offsetof(ALockpickPuzzle, baseShakeDamageFactor) == 0x338, "layout");
static_assert(offsetof(ALockpickPuzzle, hasReset) == 0x33d, "layout");
static_assert(offsetof(ALockpickPuzzle, targetedBobbyPinAngle) == 0x344, "layout");
static_assert(offsetof(ALockpickPuzzle, targetedScrewDriverAngle) == 0x348, "layout");
static_assert(offsetof(ALockpickPuzzle, bobbyPinAngle) == 0x34c, "layout");
static_assert(offsetof(ALockpickPuzzle, screwDriverAngle) == 0x350, "layout");
static_assert(offsetof(ALockpickPuzzle, maxFailAngle) == 0x354, "layout");
static_assert(offsetof(ALockpickPuzzle, bobbyPinHealth) == 0x358, "layout");
static_assert(offsetof(ALockpickPuzzle, boobyPinBroke) == 0x368, "layout");
static_assert(offsetof(ALockpickPuzzle, isUnlocked) == 0x369, "layout");
static_assert(offsetof(ALockpickPuzzle, printLogToOutput) == 0x36b, "layout");
static_assert(offsetof(ALockpickPuzzle, dfcRangeMin) == 0x370, "layout");
static_assert(offsetof(ALockpickPuzzle, dfcRangeMax) == 0x380, "layout");
static_assert(offsetof(ALockpickPuzzle, screwDriverRangeMin) == 0x390, "layout");
static_assert(offsetof(ALockpickPuzzle, screwDriverRangeMax) == 0x3a0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyAngleMargins) == 0x3b0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyRotationMarginBefore) == 0x3c0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyRotationMarginAfter) == 0x3d0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyTimeMargins) == 0x3e0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyScrewDriverFactorA) == 0x3f0, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyScrewDriverFactorB) == 0x400, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyUnlockingTimes) == 0x410, "layout");
static_assert(offsetof(ALockpickPuzzle, difficultyHealthDrops) == 0x420, "layout");
static_assert(offsetof(ALockpickPuzzle, currentTime) == 0x430, "layout");
static_assert(offsetof(ALockpickPuzzle, elapsedTime) == 0x434, "layout");
static_assert(offsetof(ALockpickPuzzle, tempTimer) == 0x438, "layout");
static_assert(offsetof(ALockpickPuzzle, flag43c) == 0x43c, "layout");
static_assert(offsetof(ALockpickPuzzle, flag43d) == 0x43d, "layout");
static_assert(offsetof(ALockpickPuzzle, flag43e) == 0x43e, "layout");
static_assert(offsetof(ALockpickPuzzle, flag43f) == 0x43f, "layout");
static_assert(offsetof(ALockpickPuzzle, flag440) == 0x440, "layout");
static_assert(offsetof(ALockpickPuzzle, shakeTimer) == 0x448, "layout");
static_assert(offsetof(ALockpickPuzzle, shakeDuration) == 0x44c, "layout");
static_assert(offsetof(ALockpickPuzzle, shakeAmplitude) == 0x450, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_454) == 0x454, "layout");
static_assert(offsetof(ALockpickPuzzle, shakeDurationBase) == 0x460, "layout");
static_assert(offsetof(ALockpickPuzzle, shakeAmplitudeBase) == 0x464, "layout");
static_assert(sizeof(ALockpickPuzzle) == 0x498, "layout");
static_assert(offsetof(ALockpickPuzzle, releaseDelay) == 0x468, "layout");
static_assert(offsetof(ALockpickPuzzle, releaseDuration) == 0x46c, "layout");
static_assert(offsetof(ALockpickPuzzle, resistanceAngle) == 0x490, "layout");
static_assert(offsetof(ALockpickPuzzle, isTakingDamage) == 0x33c, "layout");
static_assert(offsetof(ALockpickPuzzle, flag36a) == 0x36a, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_470) == 0x470, "layout");
static_assert(offsetof(ALockpickPuzzle, releaseScrewDriverAngle) == 0x474, "layout");
static_assert(offsetof(ALockpickPuzzle, extraReleaseCount) == 0x480, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_35c) == 0x35c, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_360) == 0x360, "layout");
static_assert(offsetof(ALockpickPuzzle, flag441) == 0x441, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_444) == 0x444, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_458) == 0x458, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_45c) == 0x45c, "layout");
static_assert(offsetof(ALockpickPuzzle, unknown_478) == 0x478, "layout");
static_assert(offsetof(ALockpickPuzzle, flag47c) == 0x47c, "layout");
