#pragma once
// Known fields of ASeasonAstralProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ASeasonAstralProfile {
public:
    uint8 unknown_000[0x328];
    class AAstralProfile* manipulationAstralObject;             // 0x328
    float orbitToSurfaceAngle;                                  // 0x330
    float baseDistance;                                         // 0x334
    float sunHours;                                             // 0x338
    float sunHourCenter;                                        // 0x33c

#include "methods/ASeasonAstralProfile.h"
};

static_assert(offsetof(ASeasonAstralProfile, manipulationAstralObject) == 0x328, "layout");
static_assert(offsetof(ASeasonAstralProfile, orbitToSurfaceAngle) == 0x330, "layout");
static_assert(offsetof(ASeasonAstralProfile, baseDistance) == 0x334, "layout");
static_assert(offsetof(ASeasonAstralProfile, sunHours) == 0x338, "layout");
static_assert(offsetof(ASeasonAstralProfile, sunHourCenter) == 0x33c, "layout");
static_assert(sizeof(ASeasonAstralProfile) == 0x340, "layout");
