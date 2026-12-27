#pragma once
// Known fields of FBU_UpgradeDetailsStruct. To name more, split an unknown_ block.
#include "core.h"

struct FBU_UpgradeDetailsStruct {
public:
    int32 UpgradeLevel;                                         // 0x000
    uint8 unknown_004[0x4];
    class UMaterialInterface* MaterialForSet;                   // 0x008
    int32 MaterialSetIndex;                                     // 0x010
    float Price;                                                // 0x014
    bool DoManipulateExistance;                                 // 0x018
    bool UpgradeExistanceTargetState;                           // 0x019
    uint8 unknown_01a[0x6];
};

static_assert(offsetof(FBU_UpgradeDetailsStruct, UpgradeLevel) == 0x0, "layout");
static_assert(offsetof(FBU_UpgradeDetailsStruct, MaterialForSet) == 0x8, "layout");
static_assert(offsetof(FBU_UpgradeDetailsStruct, MaterialSetIndex) == 0x10, "layout");
static_assert(offsetof(FBU_UpgradeDetailsStruct, Price) == 0x14, "layout");
static_assert(offsetof(FBU_UpgradeDetailsStruct, DoManipulateExistance) == 0x18, "layout");
static_assert(offsetof(FBU_UpgradeDetailsStruct, UpgradeExistanceTargetState) == 0x19, "layout");
static_assert(sizeof(FBU_UpgradeDetailsStruct) == 0x20, "layout");
