#pragma once
// Known fields of FTS_PayData. To name more, split an unknown_ block.
#include "core.h"

struct FTS_PayData {
public:
    float PayTime;                                              // 0x000
    float PayedAmount;                                          // 0x004
};

static_assert(offsetof(FTS_PayData, PayTime) == 0x0, "layout");
static_assert(offsetof(FTS_PayData, PayedAmount) == 0x4, "layout");
static_assert(sizeof(FTS_PayData) == 0x8, "layout");
