#pragma once
// Known fields of FDrugsSubData. To name more, split an unknown_ block.
#include "core.h"

struct FDrugsSubData {
public:
    float speedMultiplier;                                      // 0x000
    float staminaMultiplier;                                    // 0x004
};

static_assert(offsetof(FDrugsSubData, speedMultiplier) == 0x0, "layout");
static_assert(offsetof(FDrugsSubData, staminaMultiplier) == 0x4, "layout");
static_assert(sizeof(FDrugsSubData) == 0x8, "layout");
