#pragma once
// Known fields of UAbsorbedSubstanceComp (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UAbsorbedSubstanceComp {
public:
    uint8 unknown_000[0x20];
    void* outerPrivate;                                         // 0x020
    uint8 unknown_028[0xc8];
    float takenTime;                                            // 0x0f0
    float tempCheckTime;                                        // 0x0f4
    float takenMass;                                            // 0x0f8
    float takeAddictedLevel;                                    // 0x0fc
    float takeAddictedFactor;                                   // 0x100
    float takeToleranceLevel;                                   // 0x104
    float takeToleranceFactor;                                  // 0x108
    float calcRateAbsorption;                                   // 0x10c
    float calcRateDecomposition;                                // 0x110
    float calcRateExcretion;                                    // 0x114
    float calcPower;                                            // 0x118
    float MassToPowerFactor;                                    // 0x11c
    int32 SAEMajorVersion;                                      // 0x120
    int32 SAESubVersion;                                        // 0x124
    bool stillEffective;                                        // 0x128
    bool injectionCalculated;                                   // 0x129
    uint8 unknown_12a[0x6];
    class UEB_BaseFactors* takenBase;                           // 0x130
    class UEB_BodyHealth* takenHealth;                          // 0x138
    class UEB_Spirit* takenSpirit;                              // 0x140
    class UEB_Perception* takenPerception;                      // 0x148
    class UEB_BrainFunctions* takenBrainFuncs;                  // 0x150
    class UEB_Physical* takenPhysical;                          // 0x158
    class AActiveSubstance* drugPointer;                        // 0x160
    int32 substanceIndex;                                       // 0x168
    uint8 unknown_16c[0x4];

#include "methods/UAbsorbedSubstanceComp.h"
};

static_assert(offsetof(UAbsorbedSubstanceComp, outerPrivate) == 0x20, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenTime) == 0xf0, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, tempCheckTime) == 0xf4, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenMass) == 0xf8, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takeAddictedLevel) == 0xfc, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takeAddictedFactor) == 0x100, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takeToleranceLevel) == 0x104, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takeToleranceFactor) == 0x108, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, calcRateAbsorption) == 0x10c, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, calcRateDecomposition) == 0x110, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, calcRateExcretion) == 0x114, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, calcPower) == 0x118, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, MassToPowerFactor) == 0x11c, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, SAEMajorVersion) == 0x120, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, SAESubVersion) == 0x124, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, stillEffective) == 0x128, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, injectionCalculated) == 0x129, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenBase) == 0x130, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenHealth) == 0x138, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenSpirit) == 0x140, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenPerception) == 0x148, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenBrainFuncs) == 0x150, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, takenPhysical) == 0x158, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, drugPointer) == 0x160, "layout");
static_assert(offsetof(UAbsorbedSubstanceComp, substanceIndex) == 0x168, "layout");
static_assert(sizeof(UAbsorbedSubstanceComp) == 0x170, "layout");
