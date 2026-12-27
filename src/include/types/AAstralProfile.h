#pragma once
// Known fields of AAstralProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AAstralProfile {
public:
    uint8 unknown_000[0x328];
    float ligthPower;                                           // 0x328
    bool isEmmitingEnergy;                                      // 0x32c
    uint8 unknown_32d[0x3];
    float emmitPower;                                           // 0x330
    float heatEmmitingPerc;                                     // 0x334
    float orbitToSurfaceAngle;                                  // 0x338
    float baseDistance;                                         // 0x33c

#include "methods/AAstralProfile.h"
};

static_assert(offsetof(AAstralProfile, ligthPower) == 0x328, "layout");
static_assert(offsetof(AAstralProfile, isEmmitingEnergy) == 0x32c, "layout");
static_assert(offsetof(AAstralProfile, emmitPower) == 0x330, "layout");
static_assert(offsetof(AAstralProfile, heatEmmitingPerc) == 0x334, "layout");
static_assert(offsetof(AAstralProfile, orbitToSurfaceAngle) == 0x338, "layout");
static_assert(offsetof(AAstralProfile, baseDistance) == 0x33c, "layout");
static_assert(sizeof(AAstralProfile) == 0x340, "layout");
