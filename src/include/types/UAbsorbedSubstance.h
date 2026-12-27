#pragma once
// Known fields of UAbsorbedSubstance (Unreal parent: UObject). To name more, split an unknown_ block.
#include "core.h"

class UAbsorbedSubstance {
public:
    uint8 unknown_000[0x28];
    float takenTime;                                            // 0x028
    float takenMass;                                            // 0x02c
    float currentConcetration;                                  // 0x030
    float takeAddictedLevel;                                    // 0x034
    float takeAddictedFactor;                                   // 0x038
    float takeToleranceLevel;                                   // 0x03c
    float takeToleranceFactor;                                  // 0x040
    float calcRateAbsorption;                                   // 0x044
    float calcRateDecomposition;                                // 0x048
    float calcRateExcretion;                                    // 0x04c
    float calcPower;                                            // 0x050
    bool stillEffective;                                        // 0x054
    bool injectionCalculated;                                   // 0x055
    uint8 unknown_056[0x2];
    class UEB_BaseFactors* takenBase;                           // 0x058
    class UEB_BodyHealth* takenHealth;                          // 0x060
    class UEB_Spirit* takenSpirit;                              // 0x068
    class UEB_Perception* takenPerception;                      // 0x070
    class UEB_BrainFunctions* takenBrainFuncs;                  // 0x078
    class UEB_Physical* takenPhysical;                          // 0x080
    class AActiveSubstance* drugPointer;                        // 0x088
    int32 substanceIndex;                                       // 0x090
    uint8 unknown_094[0x4];

#include "methods/UAbsorbedSubstance.h"
};

static_assert(offsetof(UAbsorbedSubstance, takenTime) == 0x28, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenMass) == 0x2c, "layout");
static_assert(offsetof(UAbsorbedSubstance, currentConcetration) == 0x30, "layout");
static_assert(offsetof(UAbsorbedSubstance, takeAddictedLevel) == 0x34, "layout");
static_assert(offsetof(UAbsorbedSubstance, takeAddictedFactor) == 0x38, "layout");
static_assert(offsetof(UAbsorbedSubstance, takeToleranceLevel) == 0x3c, "layout");
static_assert(offsetof(UAbsorbedSubstance, takeToleranceFactor) == 0x40, "layout");
static_assert(offsetof(UAbsorbedSubstance, calcRateAbsorption) == 0x44, "layout");
static_assert(offsetof(UAbsorbedSubstance, calcRateDecomposition) == 0x48, "layout");
static_assert(offsetof(UAbsorbedSubstance, calcRateExcretion) == 0x4c, "layout");
static_assert(offsetof(UAbsorbedSubstance, calcPower) == 0x50, "layout");
static_assert(offsetof(UAbsorbedSubstance, stillEffective) == 0x54, "layout");
static_assert(offsetof(UAbsorbedSubstance, injectionCalculated) == 0x55, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenBase) == 0x58, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenHealth) == 0x60, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenSpirit) == 0x68, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenPerception) == 0x70, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenBrainFuncs) == 0x78, "layout");
static_assert(offsetof(UAbsorbedSubstance, takenPhysical) == 0x80, "layout");
static_assert(offsetof(UAbsorbedSubstance, drugPointer) == 0x88, "layout");
static_assert(offsetof(UAbsorbedSubstance, substanceIndex) == 0x90, "layout");
static_assert(sizeof(UAbsorbedSubstance) == 0x98, "layout");
