#pragma once
// Known fields of AAS_Tryptamina (Unreal parent: AActiveSubstance). To name more, split an unknown_ block.
#include "core.h"

class AAS_Tryptamina {
public:
    uint8 unknown_000[0x328];
    class UEB_BaseFactors* BaseFactors;                         // 0x328
    FName substanceName;                                        // 0x330
    int32 innerIndex;                                           // 0x338
    uint8 unknown_33c[0x4];
    class UEB_BodyHealth* BodyFastImpact;                       // 0x340
    class UEB_BodyHealth* BodyAddictionImpact;                  // 0x348
    class UEB_BodyHealth* BodyExcretionImpact;                  // 0x350
    class UEB_Spirit* SpiritFastImpact;                         // 0x358
    class UEB_Spirit* SpiritAddictionImpact;                    // 0x360
    class UEB_Spirit* SpiritExcretionImpact;                    // 0x368
    class UEB_Perception* PerceptionFastImpact;                 // 0x370
    class UEB_Perception* PerceptionAddictionImpact;            // 0x378
    class UEB_Perception* PerceptionExcretionImpact;            // 0x380
    class UEB_BrainFunctions* BrainFuncsFastImpact;             // 0x388
    class UEB_BrainFunctions* BrainFuncsAddictionImpact;        // 0x390
    class UEB_BrainFunctions* BrainFuncsExcretionImpact;        // 0x398
    class UEB_Physical* PhysicalFastImpact;                     // 0x3a0
    class UEB_Physical* PhysicalAddictionImpact;                // 0x3a8
    class UEB_Physical* PhysicalExcretionImpact;                // 0x3b0
    float neutralPurityPoint;                                   // 0x3b8
    float goodPurityPoint;                                      // 0x3bc
    float neutralQualityPoint;                                  // 0x3c0
    float goodQualityPoint;                                     // 0x3c4
    float fullToleranceAchiveIn;                                // 0x3c8
    float maxToleranceFactor;                                   // 0x3cc
    float fullAddictionAchiveIn;                                // 0x3d0
    float toleranceRecoveryDays;                                // 0x3d4
    float addictionRecoveryDays;                                // 0x3d8
    float pruityDebug;                                          // 0x3dc
    float qualityDebug;                                         // 0x3e0
    uint8 unknown_3e4[0x4];

#include "methods/AAS_Tryptamina.h"
};

static_assert(offsetof(AAS_Tryptamina, BaseFactors) == 0x328, "layout");
static_assert(offsetof(AAS_Tryptamina, substanceName) == 0x330, "layout");
static_assert(offsetof(AAS_Tryptamina, innerIndex) == 0x338, "layout");
static_assert(offsetof(AAS_Tryptamina, BodyFastImpact) == 0x340, "layout");
static_assert(offsetof(AAS_Tryptamina, BodyAddictionImpact) == 0x348, "layout");
static_assert(offsetof(AAS_Tryptamina, BodyExcretionImpact) == 0x350, "layout");
static_assert(offsetof(AAS_Tryptamina, SpiritFastImpact) == 0x358, "layout");
static_assert(offsetof(AAS_Tryptamina, SpiritAddictionImpact) == 0x360, "layout");
static_assert(offsetof(AAS_Tryptamina, SpiritExcretionImpact) == 0x368, "layout");
static_assert(offsetof(AAS_Tryptamina, PerceptionFastImpact) == 0x370, "layout");
static_assert(offsetof(AAS_Tryptamina, PerceptionAddictionImpact) == 0x378, "layout");
static_assert(offsetof(AAS_Tryptamina, PerceptionExcretionImpact) == 0x380, "layout");
static_assert(offsetof(AAS_Tryptamina, BrainFuncsFastImpact) == 0x388, "layout");
static_assert(offsetof(AAS_Tryptamina, BrainFuncsAddictionImpact) == 0x390, "layout");
static_assert(offsetof(AAS_Tryptamina, BrainFuncsExcretionImpact) == 0x398, "layout");
static_assert(offsetof(AAS_Tryptamina, PhysicalFastImpact) == 0x3a0, "layout");
static_assert(offsetof(AAS_Tryptamina, PhysicalAddictionImpact) == 0x3a8, "layout");
static_assert(offsetof(AAS_Tryptamina, PhysicalExcretionImpact) == 0x3b0, "layout");
static_assert(offsetof(AAS_Tryptamina, neutralPurityPoint) == 0x3b8, "layout");
static_assert(offsetof(AAS_Tryptamina, goodPurityPoint) == 0x3bc, "layout");
static_assert(offsetof(AAS_Tryptamina, neutralQualityPoint) == 0x3c0, "layout");
static_assert(offsetof(AAS_Tryptamina, goodQualityPoint) == 0x3c4, "layout");
static_assert(offsetof(AAS_Tryptamina, fullToleranceAchiveIn) == 0x3c8, "layout");
static_assert(offsetof(AAS_Tryptamina, maxToleranceFactor) == 0x3cc, "layout");
static_assert(offsetof(AAS_Tryptamina, fullAddictionAchiveIn) == 0x3d0, "layout");
static_assert(offsetof(AAS_Tryptamina, toleranceRecoveryDays) == 0x3d4, "layout");
static_assert(offsetof(AAS_Tryptamina, addictionRecoveryDays) == 0x3d8, "layout");
static_assert(offsetof(AAS_Tryptamina, pruityDebug) == 0x3dc, "layout");
static_assert(offsetof(AAS_Tryptamina, qualityDebug) == 0x3e0, "layout");
static_assert(sizeof(AAS_Tryptamina) == 0x3e8, "layout");
