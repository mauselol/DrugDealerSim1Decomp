#pragma once
// Known fields of FTS_ConnectionData. To name more, split an unknown_ block.
#include "core.h"
#include "types/FTS_PayData.h"
#include "types/FTS_UpgradeBuyData.h"

struct FTS_ConnectionData {
public:
    int32 ConnectionIndex;                                      // 0x000
    int32 EntIndexA;                                            // 0x004
    int32 EntIndexB;                                            // 0x008
    float TotalDistance;                                        // 0x00c
    float DugDistance;                                          // 0x010
    float MoneyForDig;                                          // 0x014
    float MoneySpend;                                           // 0x018
    float CurrentDigSpeedPerHour;                               // 0x01c
    float CurrentHourCost;                                      // 0x020
    float CurrentMeterCost;                                     // 0x024
    float CurrentWorkersWalkSpeed;                              // 0x028
    float CurrentWorkDigTime;                                   // 0x02c
    float CurrentDEASeekSpeedFactor;                            // 0x030
    float CurrentWorkersEffieciency;                            // 0x034
    int32 BaseWorkersCount;                                     // 0x038
    float CreationTime;                                         // 0x03c
    TArray<FTS_PayData> PayLog;                                 // 0x040
    TArray<FTS_UpgradeBuyData> UpgradesLog;                     // 0x050
    bool Done;                                                  // 0x060
    uint8 unknown_061[0x3];
    int32 RaidedCount;                                          // 0x064
    float LastReportedProgress;                                 // 0x068
    float NextProgressReport;                                   // 0x06c
    float LastReportedRaidProgress;                             // 0x070
    float NextRaidProgressReport;                               // 0x074
    bool BeeingRaided;                                          // 0x078
    uint8 unknown_079[0x3];
    float RaidedDistance;                                       // 0x07c
    float RaidedPerc;                                           // 0x080
    bool RaidedEntranceA;                                       // 0x084
    bool RaidedEntranceB;                                       // 0x085
    uint8 unknown_086[0x2];
    float RaidTime;                                             // 0x088
    float DoubleRaidTime;                                       // 0x08c
    float DoubleRaidProgress;                                   // 0x090
    float EndRaidTime;                                          // 0x094
    int32 RaidChainIndex;                                       // 0x098
    int32 OldConnectionIndex;                                   // 0x09c
    float RaidLeftTime;                                         // 0x0a0
    uint8 unknown_0a4[0x4];
};

static_assert(offsetof(FTS_ConnectionData, ConnectionIndex) == 0x0, "layout");
static_assert(offsetof(FTS_ConnectionData, EntIndexA) == 0x4, "layout");
static_assert(offsetof(FTS_ConnectionData, EntIndexB) == 0x8, "layout");
static_assert(offsetof(FTS_ConnectionData, TotalDistance) == 0xc, "layout");
static_assert(offsetof(FTS_ConnectionData, DugDistance) == 0x10, "layout");
static_assert(offsetof(FTS_ConnectionData, MoneyForDig) == 0x14, "layout");
static_assert(offsetof(FTS_ConnectionData, MoneySpend) == 0x18, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentDigSpeedPerHour) == 0x1c, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentHourCost) == 0x20, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentMeterCost) == 0x24, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentWorkersWalkSpeed) == 0x28, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentWorkDigTime) == 0x2c, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentDEASeekSpeedFactor) == 0x30, "layout");
static_assert(offsetof(FTS_ConnectionData, CurrentWorkersEffieciency) == 0x34, "layout");
static_assert(offsetof(FTS_ConnectionData, BaseWorkersCount) == 0x38, "layout");
static_assert(offsetof(FTS_ConnectionData, CreationTime) == 0x3c, "layout");
static_assert(offsetof(FTS_ConnectionData, PayLog) == 0x40, "layout");
static_assert(offsetof(FTS_ConnectionData, UpgradesLog) == 0x50, "layout");
static_assert(offsetof(FTS_ConnectionData, Done) == 0x60, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidedCount) == 0x64, "layout");
static_assert(offsetof(FTS_ConnectionData, LastReportedProgress) == 0x68, "layout");
static_assert(offsetof(FTS_ConnectionData, NextProgressReport) == 0x6c, "layout");
static_assert(offsetof(FTS_ConnectionData, LastReportedRaidProgress) == 0x70, "layout");
static_assert(offsetof(FTS_ConnectionData, NextRaidProgressReport) == 0x74, "layout");
static_assert(offsetof(FTS_ConnectionData, BeeingRaided) == 0x78, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidedDistance) == 0x7c, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidedPerc) == 0x80, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidedEntranceA) == 0x84, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidedEntranceB) == 0x85, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidTime) == 0x88, "layout");
static_assert(offsetof(FTS_ConnectionData, DoubleRaidTime) == 0x8c, "layout");
static_assert(offsetof(FTS_ConnectionData, DoubleRaidProgress) == 0x90, "layout");
static_assert(offsetof(FTS_ConnectionData, EndRaidTime) == 0x94, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidChainIndex) == 0x98, "layout");
static_assert(offsetof(FTS_ConnectionData, OldConnectionIndex) == 0x9c, "layout");
static_assert(offsetof(FTS_ConnectionData, RaidLeftTime) == 0xa0, "layout");
static_assert(sizeof(FTS_ConnectionData) == 0xa8, "layout");
