#pragma once
// Known fields of FTS_ConnectionWorkUpgrade. To name more, split an unknown_ block.
#include "core.h"

struct FTS_ConnectionWorkUpgrade {
public:
    float calcDigSpeed;                                         // 0x000
    int32 UpgradeIndex;                                         // 0x004
    int32 forceBuild;                                           // 0x008
    uint8 unknown_00c[0x4];
    FString UpgradeName;                                        // 0x010
    float UpgradePrice;                                         // 0x020
    float UpgradePriceForAlreadyDugMeter;                       // 0x024
    float UnlockProgress;                                       // 0x028
    bool CheckForDistance;                                      // 0x02c
    uint8 unknown_02d[0x3];
    float MinUnlockDistance;                                    // 0x030
    int32 AdditionalWorkersCount;                               // 0x034
    float AdditionalWorkersEfficiency;                          // 0x038
    float AdditionalCostPerHour;                                // 0x03c
    float AdditionalCostPerMeter;                               // 0x040
    float DEARaidSeekSpeedFactor;                               // 0x044
    float WorkersWalkSpeedFactor;                               // 0x048
    float WorkProlongFactor;                                    // 0x04c
    bool CanUpgradeBeUsedParallel;                              // 0x050
    bool CanUpgradeBeCancelled;                                 // 0x051
    bool DEARaided;                                             // 0x052
    bool DEARecoveryPossible;                                   // 0x053
    float DEARecoveryCost;                                      // 0x054
    bool Enabled;                                               // 0x058
    uint8 unknown_059[0x3];
    int32 UsingConnectionIndex;                                 // 0x05c
    uint8 WorkingInConnections_raw[0x50];  // TSet<int32>, 0x060
};

static_assert(offsetof(FTS_ConnectionWorkUpgrade, calcDigSpeed) == 0x0, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UpgradeIndex) == 0x4, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, forceBuild) == 0x8, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UpgradeName) == 0x10, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UpgradePrice) == 0x20, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UpgradePriceForAlreadyDugMeter) == 0x24, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UnlockProgress) == 0x28, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, CheckForDistance) == 0x2c, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, MinUnlockDistance) == 0x30, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, AdditionalWorkersCount) == 0x34, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, AdditionalWorkersEfficiency) == 0x38, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, AdditionalCostPerHour) == 0x3c, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, AdditionalCostPerMeter) == 0x40, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, DEARaidSeekSpeedFactor) == 0x44, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, WorkersWalkSpeedFactor) == 0x48, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, WorkProlongFactor) == 0x4c, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, CanUpgradeBeUsedParallel) == 0x50, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, CanUpgradeBeCancelled) == 0x51, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, DEARaided) == 0x52, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, DEARecoveryPossible) == 0x53, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, DEARecoveryCost) == 0x54, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, Enabled) == 0x58, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, UsingConnectionIndex) == 0x5c, "layout");
static_assert(offsetof(FTS_ConnectionWorkUpgrade, WorkingInConnections_raw) == 0x60, "layout");
static_assert(sizeof(FTS_ConnectionWorkUpgrade) == 0xb0, "layout");
