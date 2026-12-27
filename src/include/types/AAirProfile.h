#pragma once
// Known fields of AAirProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AAirProfile {
public:
    uint8 unknown_000[0x328];
    float airTemp;                                              // 0x328
    float airMinTemp;                                           // 0x32c
    float airMaxTemp;                                           // 0x330
    float rainChance;                                           // 0x334
    float rainDensity;                                          // 0x338
    float stromChance;                                          // 0x33c

#include "methods/AAirProfile.h"
};

static_assert(offsetof(AAirProfile, airTemp) == 0x328, "layout");
static_assert(offsetof(AAirProfile, airMinTemp) == 0x32c, "layout");
static_assert(offsetof(AAirProfile, airMaxTemp) == 0x330, "layout");
static_assert(offsetof(AAirProfile, rainChance) == 0x334, "layout");
static_assert(offsetof(AAirProfile, rainDensity) == 0x338, "layout");
static_assert(offsetof(AAirProfile, stromChance) == 0x33c, "layout");
static_assert(sizeof(AAirProfile) == 0x340, "layout");
