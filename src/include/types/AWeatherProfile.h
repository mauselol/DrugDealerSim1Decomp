#pragma once
// Known fields of AWeatherProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AWeatherProfile {
public:
    uint8 unknown_000[0x328];
    int32 yearDaysLen;                                          // 0x328
    float defaultSunrise;                                       // 0x32c
    float defaultSunset;                                        // 0x330
    uint8 unknown_334[0x4];
    TArray<class ASeasonProfile*> Seasons;                      // 0x338
    class AWorldTimeAndConditions* rootHandler;                 // 0x348
    bool inited;                                                // 0x350
    uint8 unknown_351[0x7];
    class ATimeProfile* currentTimeInstance;                    // 0x358
    int32 seasonsDefined;                                       // 0x360
    uint8 unknown_364[0x4];
    TArray<float> sunDataSunrises;                              // 0x368
    TArray<float> sunDataSunsets;                               // 0x378
    TArray<float> seasonScheme;                                 // 0x388
    TArray<float> seasonBasicTemperature;                       // 0x398
    TArray<float> seasonNightTemperature;                       // 0x3a8
    float totalSeasonWage;                                      // 0x3b8
    uint8 unknown_3bc[0x4];
    TArray<int32> seasonA;                                      // 0x3c0
    TArray<int32> seasonB;                                      // 0x3d0
    TArray<float> impactA;                                      // 0x3e0
    TArray<float> impactB;                                      // 0x3f0
    int32 daysCounter;                                          // 0x400
    bool tempTest;                                              // 0x404
    uint8 unknown_405[0x3];
    class ASeasonProfile* tempSeasonProfileA;                   // 0x408
    class ASeasonProfile* tempSeasonProfileB;                   // 0x410
    class AAirProfile* tempAirProfileA;                         // 0x418
    class AAirProfile* tempAirProfileB;                         // 0x420
    uint8 unknown_428[0x8];

#include "methods/AWeatherProfile.h"
};

static_assert(offsetof(AWeatherProfile, yearDaysLen) == 0x328, "layout");
static_assert(offsetof(AWeatherProfile, defaultSunrise) == 0x32c, "layout");
static_assert(offsetof(AWeatherProfile, defaultSunset) == 0x330, "layout");
static_assert(offsetof(AWeatherProfile, Seasons) == 0x338, "layout");
static_assert(offsetof(AWeatherProfile, rootHandler) == 0x348, "layout");
static_assert(offsetof(AWeatherProfile, inited) == 0x350, "layout");
static_assert(offsetof(AWeatherProfile, currentTimeInstance) == 0x358, "layout");
static_assert(offsetof(AWeatherProfile, seasonsDefined) == 0x360, "layout");
static_assert(offsetof(AWeatherProfile, sunDataSunrises) == 0x368, "layout");
static_assert(offsetof(AWeatherProfile, sunDataSunsets) == 0x378, "layout");
static_assert(offsetof(AWeatherProfile, seasonScheme) == 0x388, "layout");
static_assert(offsetof(AWeatherProfile, seasonBasicTemperature) == 0x398, "layout");
static_assert(offsetof(AWeatherProfile, seasonNightTemperature) == 0x3a8, "layout");
static_assert(offsetof(AWeatherProfile, totalSeasonWage) == 0x3b8, "layout");
static_assert(offsetof(AWeatherProfile, seasonA) == 0x3c0, "layout");
static_assert(offsetof(AWeatherProfile, seasonB) == 0x3d0, "layout");
static_assert(offsetof(AWeatherProfile, impactA) == 0x3e0, "layout");
static_assert(offsetof(AWeatherProfile, impactB) == 0x3f0, "layout");
static_assert(offsetof(AWeatherProfile, daysCounter) == 0x400, "layout");
static_assert(offsetof(AWeatherProfile, tempTest) == 0x404, "layout");
static_assert(offsetof(AWeatherProfile, tempSeasonProfileA) == 0x408, "layout");
static_assert(offsetof(AWeatherProfile, tempSeasonProfileB) == 0x410, "layout");
static_assert(offsetof(AWeatherProfile, tempAirProfileA) == 0x418, "layout");
static_assert(offsetof(AWeatherProfile, tempAirProfileB) == 0x420, "layout");
static_assert(sizeof(AWeatherProfile) == 0x430, "layout");
