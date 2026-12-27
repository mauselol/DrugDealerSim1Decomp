#pragma once
// Known fields of ABU_UpgradeDetails (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"
#include "types/FBU_UpgradeDetailsStruct.h"

class ABU_UpgradeDetails {
public:
    uint8 unknown_000[0x328];
    TArray<FBU_UpgradeDetailsStruct> ChangesSet;                // 0x328

#include "methods/ABU_UpgradeDetails.h"
};

static_assert(offsetof(ABU_UpgradeDetails, ChangesSet) == 0x328, "layout");
static_assert(sizeof(ABU_UpgradeDetails) == 0x338, "layout");
