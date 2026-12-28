#pragma once
// Known fields of ACepSaveTester (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ACepSaveTester {
public:
    uint8 unknown_000[0x328];
    int32 someInt;                                              // 0x328
    float ActionTimer;                                          // 0x32c

#include "methods/ACepSaveTester.h"
};

static_assert(offsetof(ACepSaveTester, someInt) == 0x328, "layout");
static_assert(offsetof(ACepSaveTester, ActionTimer) == 0x32c, "layout");
static_assert(sizeof(ACepSaveTester) == 0x330, "layout");
