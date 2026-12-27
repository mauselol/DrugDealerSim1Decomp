#pragma once
// Known fields of FTS_UpgradeBuyData. To name more, split an unknown_ block.
#include "core.h"

struct FTS_UpgradeBuyData {
public:
    float BuyTime;                                              // 0x000
    int32 UpgradeIndex;                                         // 0x004
};

static_assert(offsetof(FTS_UpgradeBuyData, BuyTime) == 0x0, "layout");
static_assert(offsetof(FTS_UpgradeBuyData, UpgradeIndex) == 0x4, "layout");
static_assert(sizeof(FTS_UpgradeBuyData) == 0x8, "layout");
