#pragma once
// Known fields of ABU_UpgradeLineActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"
#include "types/FBU_ObjectsToDetailsBridge.h"

class ABU_UpgradeLineActor {
public:
    uint8 unknown_000[0x34];
    uint8 tickFlags;                                            // 0x034, PrimaryActorTick of AActor
    uint8 unknown_035[0x2f3];
    int32 CurrentLevel;                                         // 0x328
    int32 seenMaxLevel;                                         // 0x32c
    TArray<float> SaveSpace;                                    // 0x330
    int32 MaxLevel;                                             // 0x340
    bool MaxLevelAutoAdaptAfterLoad;                            // 0x344
    bool IsMainUpgradeLine;                                     // 0x345
    uint8 unknown_346[0x2];
    class ABU_ManagerActor* BuildingUpgradeManagerPtr;          // 0x348
    int32 MainLineLevelRequirement;                             // 0x350
    uint8 unknown_354[0x4];
    TArray<FBU_ObjectsToDetailsBridge> UpgradesSettings;        // 0x358

#include "methods/ABU_UpgradeLineActor.h"
};

static_assert(offsetof(ABU_UpgradeLineActor, tickFlags) == 0x34, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, CurrentLevel) == 0x328, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, seenMaxLevel) == 0x32c, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, SaveSpace) == 0x330, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, MaxLevel) == 0x340, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, MaxLevelAutoAdaptAfterLoad) == 0x344, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, IsMainUpgradeLine) == 0x345, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, BuildingUpgradeManagerPtr) == 0x348, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, MainLineLevelRequirement) == 0x350, "layout");
static_assert(offsetof(ABU_UpgradeLineActor, UpgradesSettings) == 0x358, "layout");
static_assert(sizeof(ABU_UpgradeLineActor) == 0x368, "layout");
