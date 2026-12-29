#pragma once
// Known fields of UCepWeatherComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UCepWeatherComponent {
public:
    uint8 unknown_000[0xe8];
    class UWorld* unknown_0e8;                                  // 0x0e8
    int32 yearDaysLen;                                          // 0x0f0
    uint8 unknown_0f4[0x4];
    class USeasonAstralComponent* baseAstralSettings;           // 0x0f8
    class USeasonAstralComponent* moonSettings;                 // 0x100
    int32 moonDayHoursLength;                                   // 0x108
    int32 moonOrbitDegRot;                                      // 0x10c
    TArray<class ASeasonProfile*> Seasons;                      // 0x110
    class AWorldTimeAndConditions* rootHandler;                 // 0x120
    float enablingSunTimeMarginOnToggle;                        // 0x128
    float sunCeremonyDegMargin;                                 // 0x12c
    bool inited;                                                // 0x130
    uint8 unknown_131[0x7];
    class ATimeProfile* currentTimeInstance;                    // 0x138
    int32 seasonsDefined;                                       // 0x140
    uint8 unknown_144[0x4];
    TArray<float> sunDataSunrises;                              // 0x148
    TArray<float> sunDataSunsets;                               // 0x158
    TArray<float> sunDataNoons;                                 // 0x168
    TArray<float> sunOrbitData;                                 // 0x178
    TArray<float> sunOrbitDistanceData;                         // 0x188
    TArray<float> seasonScheme;                                 // 0x198
    TArray<float> seasonBasicTemperature;                       // 0x1a8
    TArray<float> seasonMinTemperature;                         // 0x1b8
    TArray<float> seasonMaxTemperature;                         // 0x1c8
    TArray<float> seasonRainChance;                             // 0x1d8
    TArray<float> seasonCalcRainChance;                         // 0x1e8
    TArray<float> seasonRainDensity;                            // 0x1f8
    TArray<float> seasonCloudsDayLogs;                          // 0x208
    TArray<float> seasonStormChance;                            // 0x218
    TArray<bool> seasonRainSet;                                 // 0x228
    TArray<bool> seasonFogSet;                                  // 0x238
    TArray<float> seasonRainStartHour;                          // 0x248
    TArray<float> seasonRainEndHour;                            // 0x258
    TArray<class UDayConditionsLogger_UE*> seasonClouds;        // 0x268
    TArray<class UDayConditionsLogger_UE*> seasonRainDetails;   // 0x278
    TArray<class UDayConditionsLogger_UE*> seasonHeatProfile;   // 0x288
    TArray<class UDayConditionsLogger_UE*> seasonFogLevels;     // 0x298
    TArray<float> seasonFogDensity;                             // 0x2a8
    TArray<float> seasonRainDensityA;                           // 0x2b8
    TArray<float> seasonRainDensityB;                           // 0x2c8
    TArray<float> seasonStormLength;                            // 0x2d8
    TArray<float> seasonStormOffset;                            // 0x2e8
    class UObject* tempObject;                                  // 0x2f8
    float totalSeasonWage;                                      // 0x300
    uint8 unknown_304[0x4];
    TArray<int32> seasonA;                                      // 0x308
    TArray<int32> seasonB;                                      // 0x318
    TArray<float> impactA;                                      // 0x328
    TArray<float> impactB;                                      // 0x338
    TArray<float> instabilityFactors;                           // 0x348
    int32 daysCounter;                                          // 0x358
    bool tempTest;                                              // 0x35c
    uint8 unknown_35d[0x3];
    class ASeasonProfile* tempSeasonProfileA;                   // 0x360
    class ASeasonProfile* tempSeasonProfileB;                   // 0x368
    class UAirComponent* tempAirProfileA;                       // 0x370
    class UAirComponent* tempAirProfileB;                       // 0x378
    class USeasonAstralComponent* tempSeasonAstralA;            // 0x380
    class USeasonAstralComponent* tempSeasonAstralB;            // 0x388
    uint8 unknown_390[0x1c];
    int32 maxSavedMarkups;                                      // 0x3ac
    int32 maxSavedHours;                                        // 0x3b0
    float tempDebProgress;                                      // 0x3b4
    float t1;                                                   // 0x3b8
    float t2;                                                   // 0x3bc
    float t3;                                                   // 0x3c0
    float t4;                                                   // 0x3c4
    float t5;                                                   // 0x3c8
    uint8 unknown_3cc[0x4];

#include "methods/UCepWeatherComponent.h"
};

static_assert(offsetof(UCepWeatherComponent, unknown_0e8) == 0xe8, "layout");
static_assert(offsetof(UCepWeatherComponent, yearDaysLen) == 0xf0, "layout");
static_assert(offsetof(UCepWeatherComponent, baseAstralSettings) == 0xf8, "layout");
static_assert(offsetof(UCepWeatherComponent, moonSettings) == 0x100, "layout");
static_assert(offsetof(UCepWeatherComponent, moonDayHoursLength) == 0x108, "layout");
static_assert(offsetof(UCepWeatherComponent, moonOrbitDegRot) == 0x10c, "layout");
static_assert(offsetof(UCepWeatherComponent, Seasons) == 0x110, "layout");
static_assert(offsetof(UCepWeatherComponent, rootHandler) == 0x120, "layout");
static_assert(offsetof(UCepWeatherComponent, enablingSunTimeMarginOnToggle) == 0x128, "layout");
static_assert(offsetof(UCepWeatherComponent, sunCeremonyDegMargin) == 0x12c, "layout");
static_assert(offsetof(UCepWeatherComponent, inited) == 0x130, "layout");
static_assert(offsetof(UCepWeatherComponent, currentTimeInstance) == 0x138, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonsDefined) == 0x140, "layout");
static_assert(offsetof(UCepWeatherComponent, sunDataSunrises) == 0x148, "layout");
static_assert(offsetof(UCepWeatherComponent, sunDataSunsets) == 0x158, "layout");
static_assert(offsetof(UCepWeatherComponent, sunDataNoons) == 0x168, "layout");
static_assert(offsetof(UCepWeatherComponent, sunOrbitData) == 0x178, "layout");
static_assert(offsetof(UCepWeatherComponent, sunOrbitDistanceData) == 0x188, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonScheme) == 0x198, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonBasicTemperature) == 0x1a8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonMinTemperature) == 0x1b8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonMaxTemperature) == 0x1c8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainChance) == 0x1d8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonCalcRainChance) == 0x1e8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainDensity) == 0x1f8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonCloudsDayLogs) == 0x208, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonStormChance) == 0x218, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainSet) == 0x228, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonFogSet) == 0x238, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainStartHour) == 0x248, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainEndHour) == 0x258, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonClouds) == 0x268, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainDetails) == 0x278, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonHeatProfile) == 0x288, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonFogLevels) == 0x298, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonFogDensity) == 0x2a8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainDensityA) == 0x2b8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonRainDensityB) == 0x2c8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonStormLength) == 0x2d8, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonStormOffset) == 0x2e8, "layout");
static_assert(offsetof(UCepWeatherComponent, tempObject) == 0x2f8, "layout");
static_assert(offsetof(UCepWeatherComponent, totalSeasonWage) == 0x300, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonA) == 0x308, "layout");
static_assert(offsetof(UCepWeatherComponent, seasonB) == 0x318, "layout");
static_assert(offsetof(UCepWeatherComponent, impactA) == 0x328, "layout");
static_assert(offsetof(UCepWeatherComponent, impactB) == 0x338, "layout");
static_assert(offsetof(UCepWeatherComponent, instabilityFactors) == 0x348, "layout");
static_assert(offsetof(UCepWeatherComponent, daysCounter) == 0x358, "layout");
static_assert(offsetof(UCepWeatherComponent, tempTest) == 0x35c, "layout");
static_assert(offsetof(UCepWeatherComponent, tempSeasonProfileA) == 0x360, "layout");
static_assert(offsetof(UCepWeatherComponent, tempSeasonProfileB) == 0x368, "layout");
static_assert(offsetof(UCepWeatherComponent, tempAirProfileA) == 0x370, "layout");
static_assert(offsetof(UCepWeatherComponent, tempAirProfileB) == 0x378, "layout");
static_assert(offsetof(UCepWeatherComponent, tempSeasonAstralA) == 0x380, "layout");
static_assert(offsetof(UCepWeatherComponent, tempSeasonAstralB) == 0x388, "layout");
static_assert(offsetof(UCepWeatherComponent, maxSavedMarkups) == 0x3ac, "layout");
static_assert(offsetof(UCepWeatherComponent, maxSavedHours) == 0x3b0, "layout");
static_assert(offsetof(UCepWeatherComponent, tempDebProgress) == 0x3b4, "layout");
static_assert(offsetof(UCepWeatherComponent, t1) == 0x3b8, "layout");
static_assert(offsetof(UCepWeatherComponent, t2) == 0x3bc, "layout");
static_assert(offsetof(UCepWeatherComponent, t3) == 0x3c0, "layout");
static_assert(offsetof(UCepWeatherComponent, t4) == 0x3c4, "layout");
static_assert(offsetof(UCepWeatherComponent, t5) == 0x3c8, "layout");
static_assert(sizeof(UCepWeatherComponent) == 0x3d0, "layout");
