#pragma once
// Known fields of ATimeProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ATimeProfile {
public:
    uint8 unknown_000[0x328];
    float instanceTime;                                         // 0x328
    int32 iDay;                                                 // 0x32c
    int32 iHour;                                                // 0x330
    int32 iMinute;                                              // 0x334
    float iSec;                                                 // 0x338
    float iTimeMultiplier;                                      // 0x33c
    uint8 unknown_340[0x18];

#include "methods/ATimeProfile.h"
};

static_assert(offsetof(ATimeProfile, instanceTime) == 0x328, "layout");
static_assert(offsetof(ATimeProfile, iDay) == 0x32c, "layout");
static_assert(offsetof(ATimeProfile, iHour) == 0x330, "layout");
static_assert(offsetof(ATimeProfile, iMinute) == 0x334, "layout");
static_assert(offsetof(ATimeProfile, iSec) == 0x338, "layout");
static_assert(offsetof(ATimeProfile, iTimeMultiplier) == 0x33c, "layout");
static_assert(sizeof(ATimeProfile) == 0x358, "layout");
