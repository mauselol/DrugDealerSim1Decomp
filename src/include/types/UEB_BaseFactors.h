#pragma once
// Known fields of UEB_BaseFactors (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_BaseFactors {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float Strength;                                             // 0x100
    float purity;                                               // 0x104
    float Quality;                                              // 0x108
    float addictiveness;                                        // 0x10c
    float toleranceFactor;                                      // 0x110
    float effectsEffectivnessFactor;                            // 0x114
    float rateAbsorption;                                       // 0x118
    float rateDecomposition;                                    // 0x11c
    float rateExcretion;                                        // 0x120
    float junkieHunger;                                         // 0x124

#include "methods/UEB_BaseFactors.h"
};

static_assert(offsetof(UEB_BaseFactors, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_BaseFactors, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_BaseFactors, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_BaseFactors, Strength) == 0x100, "layout");
static_assert(offsetof(UEB_BaseFactors, purity) == 0x104, "layout");
static_assert(offsetof(UEB_BaseFactors, Quality) == 0x108, "layout");
static_assert(offsetof(UEB_BaseFactors, addictiveness) == 0x10c, "layout");
static_assert(offsetof(UEB_BaseFactors, toleranceFactor) == 0x110, "layout");
static_assert(offsetof(UEB_BaseFactors, effectsEffectivnessFactor) == 0x114, "layout");
static_assert(offsetof(UEB_BaseFactors, rateAbsorption) == 0x118, "layout");
static_assert(offsetof(UEB_BaseFactors, rateDecomposition) == 0x11c, "layout");
static_assert(offsetof(UEB_BaseFactors, rateExcretion) == 0x120, "layout");
static_assert(offsetof(UEB_BaseFactors, junkieHunger) == 0x124, "layout");
static_assert(sizeof(UEB_BaseFactors) == 0x128, "layout");
