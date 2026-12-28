#pragma once
// Known fields of AWorldTimeAndConditions (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AWorldTimeAndConditions {
public:
    uint8 unknown_000[0x158];
    class USceneComponent* RootComponent;
    uint8 unknown_160[0x1c8];
    TSubclassOf<class ATimeProfile> myTimeProfile;              // 0x328
    class ATimeProfile* timeProfileInstance;                    // 0x330
    bool disableWeatherSystem;                                  // 0x338
    uint8 unknown_339[0x7];
    class UAirComponent* myBaseAirProfile;                      // 0x340
    float earlyWSCeremonyHoursLength;                           // 0x348
    float earlyWSCloudsLevel;                                   // 0x34c
    float earlyWSRainLevel;                                     // 0x350
    float earlyWSFogLevel;                                      // 0x354
    class UCepWeatherComponent* weatherProfileInstance;         // 0x358
    bool disableSkyCalculations;                                // 0x360
    uint8 unknown_361[0x3];
    float standardGametimeMultiplier;                           // 0x364
    float standardCloudSpeed;                                   // 0x368
    uint8 unknown_36c[0x4];
    TSubclassOf<class AAstralProfile> sunAstralProfile;         // 0x370
    class AAstralProfile* sunBaseInstance;                      // 0x378
    class AActor* sunRotator;                                   // 0x380
    TSubclassOf<class AAstralProfile> moonAstralProfile;        // 0x388
    class AAstralProfile* moonInstance;                         // 0x390
    class AActor* moonRotator;                                  // 0x398
    float calculationInterval;                                  // 0x3a0
    int32 minNonCalcFrames;                                     // 0x3a4
    int32 innerCalcFrameSkip;                                   // 0x3a8
    uint8 unknown_3ac[0x4];
    class UWTACFactorsComponent* currentFactors;                // 0x3b0
    class UWorldPhysicsComponent* planetPhysicsData;            // 0x3b8
    bool weatherSpectrateMode;                                  // 0x3c0
    uint8 unknown_3c1[0x3];
    float currentImpactA;                                       // 0x3c4
    float currentImpactB;                                       // 0x3c8
    int32 currentSeasonA;                                       // 0x3cc
    int32 currentSeasonB;                                       // 0x3d0
    bool loadStarted;                                           // 0x3d4
    uint8 unknown_3d5[0x3];
    float absmin_UltraSKyTime;                                  // 0x3d8
    float sunrise_UltraSkyTime;                                 // 0x3dc
    float noon_UltraSkyTime;                                    // 0x3e0
    float sunset_UltraSkyTime;                                  // 0x3e4
    float absmax_UltraSKyTime;                                  // 0x3e8
    float moonPhaseLength;                                      // 0x3ec
    bool moonReportedShadows;                                   // 0x3f0
    bool sunReportedShadows;                                    // 0x3f1
    bool earlyNiceWeatherEnabled;                               // 0x3f2
    bool earlyWSCeremonyEnd;                                    // 0x3f3
    int32 earlyWSEnabledDay;                                    // 0x3f4
    float earlyWSEnabledHour;                                   // 0x3f8
    float debSaveMinute;                                        // 0x3fc
    int32 yearDaysLen;                                          // 0x400
    uint8 unknown_404[0x4];
    TArray<class UDayConditionsLogger_UE*> seasonClouds;        // 0x408
    TArray<class UDayConditionsLogger_UE*> seasonRainDetails;   // 0x418
    TArray<class UDayConditionsLogger_UE*> seasonHeatProfile;   // 0x428
    TArray<class UDayConditionsLogger_UE*> seasonFogLevels;     // 0x438
    bool debugMode;                                             // 0x448
    uint8 unknown_449[0x3];
    int32 debHour;                                              // 0x44c
    int32 debDay;                                               // 0x450
    int32 debMinute;                                            // 0x454
    float debTimeSpeed;                                         // 0x458
    FVector actorLocation;                                      // 0x45c
    FRotator actorRotation;                                     // 0x468
    uint32 unknown_474;                                         // 0x474 (cleared when a calc phase ends; no reader in the listed functions)
    uint32 unknown_478;                                         // 0x478
    int32 skippedCalcFrames;                                    // 0x47c
    uint8 calcPhase;                                            // 0x480
    uint8 unknown_481[0x7];
    bool calcRunning;                                           // 0x488
    uint8 unknown_489[0x3];
    int32 unknown_48c;                                          // 0x48c
    float unknown_490;                                          // 0x490
    uint8 unknown_494[0x4];
    class ASeasonProfile* tempSeasonProfileA;                   // 0x498
    class ASeasonProfile* tempSeasonProfileB;                   // 0x4a0
    class UAirComponent* tempAirProfileA;                       // 0x4a8
    class UAirComponent* tempAirProfileB;                       // 0x4b0
    class USeasonAstralComponent* tempSeasonAstralA;            // 0x4b8
    class USeasonAstralComponent* tempSeasonAstralB;            // 0x4c0
    TArray<float> cloudSampleHours;                             // 0x4c8
    TArray<float> cloudSampleLevels;                            // 0x4d8
    int32 cloudSampleIndex;                                     // 0x4e8
    int32 cloudSampleLimit;                                     // 0x4ec
    uint8 unknown_4f0[0x4];
    float moonPhaseMidpointDistance;                            // 0x4f4
    float* shadowCurveValues;                                   // 0x4f8
    float* shadowCurveTimes;                                    // 0x500
    int32 unknown_508;
    uint8 unknown_50c[1];
    bool ultraSkyInited;                                        // 0x50d
    bool initiationState;                                       // 0x50e
    uint8 unknown_50f[0x9];

#include "methods/AWorldTimeAndConditions.h"
};
static_assert(offsetof(AWorldTimeAndConditions, RootComponent) == 0x158, "layout");
static_assert(offsetof(AWorldTimeAndConditions, unknown_508) == 0x508, "layout");

static_assert(offsetof(AWorldTimeAndConditions, myTimeProfile) == 0x328, "layout");
static_assert(offsetof(AWorldTimeAndConditions, timeProfileInstance) == 0x330, "layout");
static_assert(offsetof(AWorldTimeAndConditions, disableWeatherSystem) == 0x338, "layout");
static_assert(offsetof(AWorldTimeAndConditions, myBaseAirProfile) == 0x340, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSCeremonyHoursLength) == 0x348, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSCloudsLevel) == 0x34c, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSRainLevel) == 0x350, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSFogLevel) == 0x354, "layout");
static_assert(offsetof(AWorldTimeAndConditions, weatherProfileInstance) == 0x358, "layout");
static_assert(offsetof(AWorldTimeAndConditions, disableSkyCalculations) == 0x360, "layout");
static_assert(offsetof(AWorldTimeAndConditions, standardGametimeMultiplier) == 0x364, "layout");
static_assert(offsetof(AWorldTimeAndConditions, standardCloudSpeed) == 0x368, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunAstralProfile) == 0x370, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunBaseInstance) == 0x378, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunRotator) == 0x380, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonAstralProfile) == 0x388, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonInstance) == 0x390, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonRotator) == 0x398, "layout");
static_assert(offsetof(AWorldTimeAndConditions, calculationInterval) == 0x3a0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, minNonCalcFrames) == 0x3a4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, innerCalcFrameSkip) == 0x3a8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, currentFactors) == 0x3b0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, planetPhysicsData) == 0x3b8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, weatherSpectrateMode) == 0x3c0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, currentImpactA) == 0x3c4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, currentImpactB) == 0x3c8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, currentSeasonA) == 0x3cc, "layout");
static_assert(offsetof(AWorldTimeAndConditions, currentSeasonB) == 0x3d0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, loadStarted) == 0x3d4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, absmin_UltraSKyTime) == 0x3d8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunrise_UltraSkyTime) == 0x3dc, "layout");
static_assert(offsetof(AWorldTimeAndConditions, noon_UltraSkyTime) == 0x3e0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunset_UltraSkyTime) == 0x3e4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, absmax_UltraSKyTime) == 0x3e8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonPhaseLength) == 0x3ec, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonReportedShadows) == 0x3f0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, sunReportedShadows) == 0x3f1, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyNiceWeatherEnabled) == 0x3f2, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSCeremonyEnd) == 0x3f3, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSEnabledDay) == 0x3f4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, earlyWSEnabledHour) == 0x3f8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debSaveMinute) == 0x3fc, "layout");
static_assert(offsetof(AWorldTimeAndConditions, yearDaysLen) == 0x400, "layout");
static_assert(offsetof(AWorldTimeAndConditions, seasonClouds) == 0x408, "layout");
static_assert(offsetof(AWorldTimeAndConditions, seasonRainDetails) == 0x418, "layout");
static_assert(offsetof(AWorldTimeAndConditions, seasonHeatProfile) == 0x428, "layout");
static_assert(offsetof(AWorldTimeAndConditions, seasonFogLevels) == 0x438, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debugMode) == 0x448, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debHour) == 0x44c, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debDay) == 0x450, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debMinute) == 0x454, "layout");
static_assert(offsetof(AWorldTimeAndConditions, debTimeSpeed) == 0x458, "layout");
static_assert(offsetof(AWorldTimeAndConditions, actorLocation) == 0x45c, "layout");
static_assert(offsetof(AWorldTimeAndConditions, actorRotation) == 0x468, "layout");
static_assert(offsetof(AWorldTimeAndConditions, unknown_474) == 0x474, "layout");
static_assert(offsetof(AWorldTimeAndConditions, unknown_478) == 0x478, "layout");
static_assert(offsetof(AWorldTimeAndConditions, calcPhase) == 0x480, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempSeasonProfileA) == 0x498, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempSeasonProfileB) == 0x4a0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempAirProfileA) == 0x4a8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempAirProfileB) == 0x4b0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempSeasonAstralA) == 0x4b8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, tempSeasonAstralB) == 0x4c0, "layout");
static_assert(offsetof(AWorldTimeAndConditions, shadowCurveValues) == 0x4f8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, shadowCurveTimes) == 0x500, "layout");
static_assert(offsetof(AWorldTimeAndConditions, ultraSkyInited) == 0x50d, "layout");
static_assert(offsetof(AWorldTimeAndConditions, initiationState) == 0x50e, "layout");
static_assert(offsetof(AWorldTimeAndConditions, moonPhaseMidpointDistance) == 0x4f4, "layout");
static_assert(offsetof(AWorldTimeAndConditions, cloudSampleHours) == 0x4c8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, cloudSampleLevels) == 0x4d8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, cloudSampleIndex) == 0x4e8, "layout");
static_assert(offsetof(AWorldTimeAndConditions, cloudSampleLimit) == 0x4ec, "layout");
static_assert(sizeof(AWorldTimeAndConditions) == 0x518, "layout");
static_assert(offsetof(AWorldTimeAndConditions, skippedCalcFrames) == 0x47c, "layout");
static_assert(offsetof(AWorldTimeAndConditions, calcRunning) == 0x488, "layout");
static_assert(offsetof(AWorldTimeAndConditions, unknown_48c) == 0x48c, "layout");
static_assert(offsetof(AWorldTimeAndConditions, unknown_490) == 0x490, "layout");
