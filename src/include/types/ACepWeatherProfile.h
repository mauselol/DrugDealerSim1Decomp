#pragma once
// Known fields of ACepWeatherProfile (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ACepWeatherProfile {
public:
    uint8 unknown_000[0x328];
    int32 yearDaysLen;                                          // 0x328
    uint8 unknown_32c[0x4];
    class USeasonAstralComponent* baseAstralSettings;           // 0x330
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
    TArray<float> seasonMinTemperature;                         // 0x3a8
    TArray<float> seasonMaxTemperature;                         // 0x3b8
    float totalSeasonWage;                                      // 0x3c8
    uint8 unknown_3cc[0x4];
    TArray<int32> seasonA;                                      // 0x3d0
    TArray<int32> seasonB;                                      // 0x3e0
    TArray<float> impactA;                                      // 0x3f0
    TArray<float> impactB;                                      // 0x400
    TArray<float> instabilityFactors;                           // 0x410
    int32 daysCounter;                                          // 0x420
    bool tempTest;                                              // 0x424
    uint8 unknown_425[0x3];
    class ASeasonProfile* tempSeasonProfileA;                   // 0x428
    class ASeasonProfile* tempSeasonProfileB;                   // 0x430
    class UAirComponent* tempAirProfileA;                       // 0x438
    class UAirComponent* tempAirProfileB;                       // 0x440
    class USeasonAstralComponent* tempSeasonAstralA;            // 0x448
    class USeasonAstralComponent* tempSeasonAstralB;            // 0x450
    int32 unknown_458;                                          // 0x458
    int32 unknown_45c;                                          // 0x45c

#include "methods/ACepWeatherProfile.h"
};

static_assert(offsetof(ACepWeatherProfile, yearDaysLen) == 0x328, "layout");
static_assert(offsetof(ACepWeatherProfile, baseAstralSettings) == 0x330, "layout");
static_assert(offsetof(ACepWeatherProfile, Seasons) == 0x338, "layout");
static_assert(offsetof(ACepWeatherProfile, rootHandler) == 0x348, "layout");
static_assert(offsetof(ACepWeatherProfile, inited) == 0x350, "layout");
static_assert(offsetof(ACepWeatherProfile, currentTimeInstance) == 0x358, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonsDefined) == 0x360, "layout");
static_assert(offsetof(ACepWeatherProfile, sunDataSunrises) == 0x368, "layout");
static_assert(offsetof(ACepWeatherProfile, sunDataSunsets) == 0x378, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonScheme) == 0x388, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonBasicTemperature) == 0x398, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonMinTemperature) == 0x3a8, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonMaxTemperature) == 0x3b8, "layout");
static_assert(offsetof(ACepWeatherProfile, totalSeasonWage) == 0x3c8, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonA) == 0x3d0, "layout");
static_assert(offsetof(ACepWeatherProfile, seasonB) == 0x3e0, "layout");
static_assert(offsetof(ACepWeatherProfile, impactA) == 0x3f0, "layout");
static_assert(offsetof(ACepWeatherProfile, impactB) == 0x400, "layout");
static_assert(offsetof(ACepWeatherProfile, instabilityFactors) == 0x410, "layout");
static_assert(offsetof(ACepWeatherProfile, daysCounter) == 0x420, "layout");
static_assert(offsetof(ACepWeatherProfile, tempTest) == 0x424, "layout");
static_assert(offsetof(ACepWeatherProfile, tempSeasonProfileA) == 0x428, "layout");
static_assert(offsetof(ACepWeatherProfile, tempSeasonProfileB) == 0x430, "layout");
static_assert(offsetof(ACepWeatherProfile, tempAirProfileA) == 0x438, "layout");
static_assert(offsetof(ACepWeatherProfile, tempAirProfileB) == 0x440, "layout");
static_assert(offsetof(ACepWeatherProfile, tempSeasonAstralA) == 0x448, "layout");
static_assert(offsetof(ACepWeatherProfile, tempSeasonAstralB) == 0x450, "layout");
static_assert(offsetof(ACepWeatherProfile, unknown_458) == 0x458, "layout");
static_assert(offsetof(ACepWeatherProfile, unknown_45c) == 0x45c, "layout");
static_assert(sizeof(ACepWeatherProfile) == 0x460, "layout");
