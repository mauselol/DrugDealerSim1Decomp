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
    bool timeMultiplierTransitionActive;                        // 0x340, our name: set by SetTimeMulptiplier
    uint8 unknown_341[0x3];
    float timeMultiplierTransitionTime;                         // 0x344, our name: transition end time
    float timeMultiplierTransitionStartTime;                    // 0x348, our name: previous end time
    float timeMultiplierTransitionEndTime;                      // 0x34c, our name: same value as 0x344
    float timeMultiplierTransitionFrom;                         // 0x350, our name: old iTimeMultiplier
    float timeMultiplierTransitionTo;                           // 0x354, our name: new multiplier

#include "methods/ATimeProfile.h"
};

static_assert(offsetof(ATimeProfile, instanceTime) == 0x328, "layout");
static_assert(offsetof(ATimeProfile, iDay) == 0x32c, "layout");
static_assert(offsetof(ATimeProfile, iHour) == 0x330, "layout");
static_assert(offsetof(ATimeProfile, iMinute) == 0x334, "layout");
static_assert(offsetof(ATimeProfile, iSec) == 0x338, "layout");
static_assert(offsetof(ATimeProfile, iTimeMultiplier) == 0x33c, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionActive) == 0x340, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionTime) == 0x344, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionStartTime) == 0x348, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionEndTime) == 0x34c, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionFrom) == 0x350, "layout");
static_assert(offsetof(ATimeProfile, timeMultiplierTransitionTo) == 0x354, "layout");
static_assert(sizeof(ATimeProfile) == 0x358, "layout");
