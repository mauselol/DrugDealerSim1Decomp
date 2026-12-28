#pragma once
// Known fields of ASeasonProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ASeasonProfile {
public:
    uint8 unknown_000[0x328];
    float lengthWage;                                           // 0x328
    uint8 unknown_32c[0x4];
    class UAirComponent* airComp;                               // 0x330
    class USeasonAstralComponent* astralSettingsComp;           // 0x338
    float seasonConditionsImpactance;                           // 0x340
    float rainChance;                                           // 0x344
    int32 worldIndex;                                           // 0x348
    float seasonMargin;                                         // 0x34c
    float unknown_350[100];                                     // 0x350
    float unknown_4e0[100];                                     // 0x4e0
    bool unknown_670;                                           // 0x670
    uint8 unknown_671[0x7];

#include "methods/ASeasonProfile.h"
};

static_assert(offsetof(ASeasonProfile, lengthWage) == 0x328, "layout");
static_assert(offsetof(ASeasonProfile, airComp) == 0x330, "layout");
static_assert(offsetof(ASeasonProfile, astralSettingsComp) == 0x338, "layout");
static_assert(offsetof(ASeasonProfile, seasonConditionsImpactance) == 0x340, "layout");
static_assert(offsetof(ASeasonProfile, rainChance) == 0x344, "layout");
static_assert(offsetof(ASeasonProfile, worldIndex) == 0x348, "layout");
static_assert(offsetof(ASeasonProfile, seasonMargin) == 0x34c, "layout");
static_assert(offsetof(ASeasonProfile, unknown_350) == 0x350, "layout");
static_assert(offsetof(ASeasonProfile, unknown_4e0) == 0x4e0, "layout");
static_assert(offsetof(ASeasonProfile, unknown_670) == 0x670, "layout");
static_assert(sizeof(ASeasonProfile) == 0x678, "layout");
