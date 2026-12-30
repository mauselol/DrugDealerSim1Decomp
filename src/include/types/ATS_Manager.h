#pragma once
// Known fields of ATS_Manager (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"
#include "types/FTS_ConnectionData.h"
#include "types/FTS_ConnectionWorkUpgrade.h"
#include "types/FTS_EntrenceData.h"
#include "types/FTS_RaidLog.h"

class ATS_Manager {
public:
    uint8 unknown_000[0x34];
    uint8 tickFlags;                                            // 0x034, PrimaryActorTick of AActor
    uint8 unknown_035[0x2f3];
    uint8 EntrancesIndex_raw[0x50];  // TMap<FString, int32>, 0x328
    uint8 EntDataIndex_raw[0x50];  // TMap<FString, int32>, 0x378
    bool TempDebA;                                              // 0x3c8
    bool TempDebB;                                              // 0x3c9
    bool TempDebC;                                              // 0x3ca
    uint8 unknown_3cb[0x5];
    uint8 EntrencesReverseIndex_raw[0x50];  // TMap<int32, FString>, 0x3d0
    TArray<FTS_EntrenceData> EntrencesData;                     // 0x420
    int32 NextIndexGen;                                         // 0x430
    int32 raidDifficultyLevel;                                  // 0x434
    TArray<int32> RaidedEntrances;                              // 0x438
    bool InstanceReady;                                         // 0x448
    uint8 unknown_449[0x7];
    TArray<float> SaveSpace0;                                   // 0x450
    TArray<float> SaveSpace1;                                   // 0x460
    TArray<float> SaveSpace2;                                   // 0x470
    TArray<float> SaveSpace3;                                   // 0x480
    uint8 MapUserEntrences_raw[0x50];  // TSet<ATS_TunnelEntrence*>, 0x490
    TArray<FTS_ConnectionData> EntConnections;                  // 0x4e0
    TArray<FTS_ConnectionWorkUpgrade> AvailableConnectionUpgrades;// 0x4f0
    uint8 UpgradesIndex_raw[0x50];  // TMap<int32, int32>, 0x500
    int32 BaseStartWorkers;                                     // 0x550
    float BaseWorkersEffieciency;                               // 0x554
    float PricePerHour;                                         // 0x558
    float MeterDigBasePrice;                                    // 0x55c
    float MeterDigSpeedPerWorkerPerGameHour;                    // 0x560
    float DigTimeHours;                                         // 0x564
    float MinDigTimeHoursAbsClamp;                              // 0x568
    float WorkersWalkBaseSpeedMetersPerGameHour;                // 0x56c
    float MinWorkersWalkSpeedAbsClamp;                          // 0x570
    float DugReportStepProgress;                                // 0x574
    float NewEntrencePrice;                                     // 0x578
    float EntranceRaidRecoveryPrice;                            // 0x57c
    bool RespectWorkingHours;                                   // 0x580
    uint8 unknown_581[0x3];
    float StartWorkingHour;                                     // 0x584
    float EndWorkingHour;                                       // 0x588
    uint8 unknown_58c[0x4];
    TSubclassOf<class ATS_TunnelEntrence> EntranceClass;        // 0x590
    float DEARaidSeekSpeedMetersPerGameHour;                    // 0x598
    float MinDEASeekSpeedAbsClamp;                              // 0x59c
    float AfterRaidCoolDownHours;                               // 0x5a0
    int32 DEARaidSeekBaseDeep;                                  // 0x5a4
    TArray<int32> DEARaidSeekDeep;                              // 0x5a8
    TArray<float> DEARaidSeekSpeed;                             // 0x5b8
    float DEARaidReportStepProgress;                            // 0x5c8
    uint8 unknown_5cc[0x4];
    TArray<FTS_RaidLog> RaidLog;                                // 0x5d0
    double workStartDayFraction;                                // 0x5e0
    double workEndDayFraction;                                  // 0x5e8
    double lastRecalcDay;                                       // 0x5f0
    float fRDT;                                                 // 0x5f8
    float TempDigDistancePerc;                                  // 0x5fc
    float LastMoneyTake;                                        // 0x600
    float LastDugDistance;                                      // 0x604
    float LastMoneyAmount;                                      // 0x608
    float LastEndRaidTime;                                      // 0x60c
    TArray<float> dugReportSteps;                               // 0x610
    TArray<float> raidReportSteps;                              // 0x620
    int32 LastRaidConnectionLoss;                               // 0x630
    int32 LastRaidEntrancesLoss;                                // 0x634
    int32 LastRaidUpgradeLoss;                                  // 0x638
    float DebugDigSpeedFactor;                                  // 0x63c
    float StateRecalcMinTime;                                   // 0x640
    int32 StateRecalcMinFrames;                                 // 0x644
    int32 NonCalcFrames;                                        // 0x648
    float NonCalcTime;                                          // 0x64c
    bool TunnelsBeeingRaided;                                   // 0x650
    bool HasCooldownLock;                                       // 0x651
    bool RaidReported;                                          // 0x652
    uint8 unknown_653[0x1];
    int32 ParallelMethodExecutionTest;                          // 0x654

#include "methods/ATS_Manager.h"
};
static_assert(offsetof(ATS_Manager, tickFlags) == 0x34, "layout");
static_assert(offsetof(ATS_Manager, workStartDayFraction) == 0x5e0, "layout");
static_assert(offsetof(ATS_Manager, workEndDayFraction) == 0x5e8, "layout");

static_assert(offsetof(ATS_Manager, EntrancesIndex_raw) == 0x328, "layout");
static_assert(offsetof(ATS_Manager, EntDataIndex_raw) == 0x378, "layout");
static_assert(offsetof(ATS_Manager, TempDebA) == 0x3c8, "layout");
static_assert(offsetof(ATS_Manager, TempDebB) == 0x3c9, "layout");
static_assert(offsetof(ATS_Manager, TempDebC) == 0x3ca, "layout");
static_assert(offsetof(ATS_Manager, EntrencesReverseIndex_raw) == 0x3d0, "layout");
static_assert(offsetof(ATS_Manager, EntrencesData) == 0x420, "layout");
static_assert(offsetof(ATS_Manager, NextIndexGen) == 0x430, "layout");
static_assert(offsetof(ATS_Manager, raidDifficultyLevel) == 0x434, "layout");
static_assert(offsetof(ATS_Manager, RaidedEntrances) == 0x438, "layout");
static_assert(offsetof(ATS_Manager, InstanceReady) == 0x448, "layout");
static_assert(offsetof(ATS_Manager, SaveSpace0) == 0x450, "layout");
static_assert(offsetof(ATS_Manager, SaveSpace1) == 0x460, "layout");
static_assert(offsetof(ATS_Manager, SaveSpace2) == 0x470, "layout");
static_assert(offsetof(ATS_Manager, SaveSpace3) == 0x480, "layout");
static_assert(offsetof(ATS_Manager, MapUserEntrences_raw) == 0x490, "layout");
static_assert(offsetof(ATS_Manager, EntConnections) == 0x4e0, "layout");
static_assert(offsetof(ATS_Manager, AvailableConnectionUpgrades) == 0x4f0, "layout");
static_assert(offsetof(ATS_Manager, UpgradesIndex_raw) == 0x500, "layout");
static_assert(offsetof(ATS_Manager, BaseStartWorkers) == 0x550, "layout");
static_assert(offsetof(ATS_Manager, BaseWorkersEffieciency) == 0x554, "layout");
static_assert(offsetof(ATS_Manager, PricePerHour) == 0x558, "layout");
static_assert(offsetof(ATS_Manager, MeterDigBasePrice) == 0x55c, "layout");
static_assert(offsetof(ATS_Manager, MeterDigSpeedPerWorkerPerGameHour) == 0x560, "layout");
static_assert(offsetof(ATS_Manager, DigTimeHours) == 0x564, "layout");
static_assert(offsetof(ATS_Manager, MinDigTimeHoursAbsClamp) == 0x568, "layout");
static_assert(offsetof(ATS_Manager, WorkersWalkBaseSpeedMetersPerGameHour) == 0x56c, "layout");
static_assert(offsetof(ATS_Manager, MinWorkersWalkSpeedAbsClamp) == 0x570, "layout");
static_assert(offsetof(ATS_Manager, DugReportStepProgress) == 0x574, "layout");
static_assert(offsetof(ATS_Manager, NewEntrencePrice) == 0x578, "layout");
static_assert(offsetof(ATS_Manager, EntranceRaidRecoveryPrice) == 0x57c, "layout");
static_assert(offsetof(ATS_Manager, RespectWorkingHours) == 0x580, "layout");
static_assert(offsetof(ATS_Manager, StartWorkingHour) == 0x584, "layout");
static_assert(offsetof(ATS_Manager, EndWorkingHour) == 0x588, "layout");
static_assert(offsetof(ATS_Manager, EntranceClass) == 0x590, "layout");
static_assert(offsetof(ATS_Manager, DEARaidSeekSpeedMetersPerGameHour) == 0x598, "layout");
static_assert(offsetof(ATS_Manager, MinDEASeekSpeedAbsClamp) == 0x59c, "layout");
static_assert(offsetof(ATS_Manager, AfterRaidCoolDownHours) == 0x5a0, "layout");
static_assert(offsetof(ATS_Manager, DEARaidSeekBaseDeep) == 0x5a4, "layout");
static_assert(offsetof(ATS_Manager, DEARaidSeekDeep) == 0x5a8, "layout");
static_assert(offsetof(ATS_Manager, DEARaidSeekSpeed) == 0x5b8, "layout");
static_assert(offsetof(ATS_Manager, DEARaidReportStepProgress) == 0x5c8, "layout");
static_assert(offsetof(ATS_Manager, RaidLog) == 0x5d0, "layout");
static_assert(offsetof(ATS_Manager, fRDT) == 0x5f8, "layout");
static_assert(offsetof(ATS_Manager, TempDigDistancePerc) == 0x5fc, "layout");
static_assert(offsetof(ATS_Manager, LastMoneyTake) == 0x600, "layout");
static_assert(offsetof(ATS_Manager, LastDugDistance) == 0x604, "layout");
static_assert(offsetof(ATS_Manager, LastMoneyAmount) == 0x608, "layout");
static_assert(offsetof(ATS_Manager, LastEndRaidTime) == 0x60c, "layout");
static_assert(offsetof(ATS_Manager, dugReportSteps) == 0x610, "layout");
static_assert(offsetof(ATS_Manager, raidReportSteps) == 0x620, "layout");
static_assert(offsetof(ATS_Manager, LastRaidConnectionLoss) == 0x630, "layout");
static_assert(offsetof(ATS_Manager, LastRaidEntrancesLoss) == 0x634, "layout");
static_assert(offsetof(ATS_Manager, LastRaidUpgradeLoss) == 0x638, "layout");
static_assert(offsetof(ATS_Manager, DebugDigSpeedFactor) == 0x63c, "layout");
static_assert(offsetof(ATS_Manager, StateRecalcMinTime) == 0x640, "layout");
static_assert(offsetof(ATS_Manager, StateRecalcMinFrames) == 0x644, "layout");
static_assert(offsetof(ATS_Manager, NonCalcFrames) == 0x648, "layout");
static_assert(offsetof(ATS_Manager, NonCalcTime) == 0x64c, "layout");
static_assert(offsetof(ATS_Manager, TunnelsBeeingRaided) == 0x650, "layout");
static_assert(offsetof(ATS_Manager, HasCooldownLock) == 0x651, "layout");
static_assert(offsetof(ATS_Manager, RaidReported) == 0x652, "layout");
static_assert(offsetof(ATS_Manager, ParallelMethodExecutionTest) == 0x654, "layout");
static_assert(sizeof(ATS_Manager) == 0x658, "layout");
static_assert(offsetof(ATS_Manager, lastRecalcDay) == 0x5f0, "layout");
