#pragma once
// Known fields of AHumanoidActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AHumanoidActor {
public:
    uint8 unknown_000[0x328];
    int32 testInt;                                              // 0x328
    uint8 unknown_32c[0x4];
    class UEB_BodyHealth* bodyHealth;                           // 0x330
    class UEB_BodyHealth* bodyHealthRecovery;                   // 0x338
    class UEB_Spirit* spiritAttitude;                           // 0x340
    class UEB_Perception* Perception;                           // 0x348
    class UEB_BrainFunctions* brainFuncs;                       // 0x350
    class UEB_Physical* physcials;                              // 0x358
    uint8 inBodySubstances_raw[0x50];  // TSet<UAbsorbedSubstanceComp*>, 0x360
    class UAddictionComp* AddictionData;                        // 0x3b0
    class UAddictionComp* ToleranceData;                        // 0x3b8
    TArray<float> SaveSpace0;                                   // 0x3c0
    TArray<float> SaveSpace1;                                   // 0x3d0
    TArray<float> SaveSpace2;                                   // 0x3e0
    TArray<float> SaveSpace3;                                   // 0x3f0
    TArray<float> SaveSpace4;                                   // 0x400
    int32 InBodySubsCount;                                      // 0x410
    int32 checkValue;                                           // 0x414
    uint8 curConcetrations_raw[0x50];  // TMap<int32, float>, 0x418
    class UAbsorbedSubstanceComp* tempCalcFactors;              // 0x468
    class ASubstancesAndEffects* SAEptr;                        // 0x470
    int32 unknown_478;                                          // 0x478
    int32 unknown_47c;                                          // 0x47c
    float unknown_480;                                          // 0x480
    int32 unknown_484;                                          // 0x484
    float unknown_488;                                          // 0x488
    int32 NonCalcMinFrames;                                     // 0x48c
    float NonCalcMinTime;                                       // 0x490
    int32 SomeDebugInteger;                                     // 0x494
    uint8 unknown_498;                                          // 0x498
    uint8 unknown_499[0x7];

#include "methods/AHumanoidActor.h"
};

static_assert(offsetof(AHumanoidActor, testInt) == 0x328, "layout");
static_assert(offsetof(AHumanoidActor, bodyHealth) == 0x330, "layout");
static_assert(offsetof(AHumanoidActor, bodyHealthRecovery) == 0x338, "layout");
static_assert(offsetof(AHumanoidActor, spiritAttitude) == 0x340, "layout");
static_assert(offsetof(AHumanoidActor, Perception) == 0x348, "layout");
static_assert(offsetof(AHumanoidActor, brainFuncs) == 0x350, "layout");
static_assert(offsetof(AHumanoidActor, physcials) == 0x358, "layout");
static_assert(offsetof(AHumanoidActor, inBodySubstances_raw) == 0x360, "layout");
static_assert(offsetof(AHumanoidActor, AddictionData) == 0x3b0, "layout");
static_assert(offsetof(AHumanoidActor, ToleranceData) == 0x3b8, "layout");
static_assert(offsetof(AHumanoidActor, SaveSpace0) == 0x3c0, "layout");
static_assert(offsetof(AHumanoidActor, SaveSpace1) == 0x3d0, "layout");
static_assert(offsetof(AHumanoidActor, SaveSpace2) == 0x3e0, "layout");
static_assert(offsetof(AHumanoidActor, SaveSpace3) == 0x3f0, "layout");
static_assert(offsetof(AHumanoidActor, SaveSpace4) == 0x400, "layout");
static_assert(offsetof(AHumanoidActor, InBodySubsCount) == 0x410, "layout");
static_assert(offsetof(AHumanoidActor, checkValue) == 0x414, "layout");
static_assert(offsetof(AHumanoidActor, curConcetrations_raw) == 0x418, "layout");
static_assert(offsetof(AHumanoidActor, tempCalcFactors) == 0x468, "layout");
static_assert(offsetof(AHumanoidActor, SAEptr) == 0x470, "layout");
static_assert(offsetof(AHumanoidActor, unknown_478) == 0x478, "layout");
static_assert(offsetof(AHumanoidActor, unknown_47c) == 0x47c, "layout");
static_assert(offsetof(AHumanoidActor, unknown_480) == 0x480, "layout");
static_assert(offsetof(AHumanoidActor, unknown_484) == 0x484, "layout");
static_assert(offsetof(AHumanoidActor, unknown_488) == 0x488, "layout");
static_assert(offsetof(AHumanoidActor, NonCalcMinFrames) == 0x48c, "layout");
static_assert(offsetof(AHumanoidActor, NonCalcMinTime) == 0x490, "layout");
static_assert(offsetof(AHumanoidActor, SomeDebugInteger) == 0x494, "layout");
static_assert(offsetof(AHumanoidActor, unknown_498) == 0x498, "layout");
static_assert(sizeof(AHumanoidActor) == 0x4a0, "layout");
