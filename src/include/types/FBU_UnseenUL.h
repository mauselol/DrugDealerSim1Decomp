#pragma once
// Known fields of FBU_UnseenUL. To name more, split an unknown_ block.
#include "core.h"
#include "types/FBU_UnseenDetailsSets.h"

struct FBU_UnseenUL {
public:
    class ABU_UpgradeLineActor* UpgradeLine;                    // 0x000
    TArray<FBU_UnseenDetailsSets> UnseenDetailsSet;             // 0x008
    int32 UnseenCount;                                          // 0x018
    uint8 unknown_01c[0x4];
};

static_assert(offsetof(FBU_UnseenUL, UpgradeLine) == 0x0, "layout");
static_assert(offsetof(FBU_UnseenUL, UnseenDetailsSet) == 0x8, "layout");
static_assert(offsetof(FBU_UnseenUL, UnseenCount) == 0x18, "layout");
static_assert(sizeof(FBU_UnseenUL) == 0x20, "layout");
