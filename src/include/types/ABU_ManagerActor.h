#pragma once
// Known fields of ABU_ManagerActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ABU_ManagerActor {
public:
    uint8 unknown_000[0x34];
    uint8 tickFlags;                                            // 0x034, PrimaryActorTick of AActor
    uint8 unknown_035[0x2f3];
    class AActor* MainBuildingTargetPtr;                        // 0x328
    TArray<class ABU_UpgradeLineActor*> UpgradeLines;           // 0x330
    uint8 SeenUpgrades_raw[0x50];  // TMap<FString, int32>, 0x340
    TArray<float> SaveSpace;                                    // 0x390
    bool HasMainLine;                                           // 0x3a0
    uint8 unknown_3a1[0x7];
    FString MainLineName;                                       // 0x3a8
    bool ReadyToUse;                                            // 0x3b8
    uint8 unknown_3b9[0x7];
    uint8 LineNameIndex_raw[0x50];  // TMap<FString, ABU_UpgradeLineActor*>, 0x3c0

#include "methods/ABU_ManagerActor.h"
};

static_assert(offsetof(ABU_ManagerActor, tickFlags) == 0x34, "layout");
static_assert(offsetof(ABU_ManagerActor, MainBuildingTargetPtr) == 0x328, "layout");
static_assert(offsetof(ABU_ManagerActor, UpgradeLines) == 0x330, "layout");
static_assert(offsetof(ABU_ManagerActor, SeenUpgrades_raw) == 0x340, "layout");
static_assert(offsetof(ABU_ManagerActor, SaveSpace) == 0x390, "layout");
static_assert(offsetof(ABU_ManagerActor, HasMainLine) == 0x3a0, "layout");
static_assert(offsetof(ABU_ManagerActor, MainLineName) == 0x3a8, "layout");
static_assert(offsetof(ABU_ManagerActor, ReadyToUse) == 0x3b8, "layout");
static_assert(offsetof(ABU_ManagerActor, LineNameIndex_raw) == 0x3c0, "layout");
static_assert(sizeof(ABU_ManagerActor) == 0x410, "layout");
