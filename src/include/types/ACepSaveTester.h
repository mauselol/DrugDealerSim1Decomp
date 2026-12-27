#pragma once
// Known fields of ACepSaveTester (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ACepSaveTester {
public:
    uint8 unknown_000[0x328];
    int32 someInt;                                              // 0x328
    uint8 unknown_32c[0x4];

#include "methods/ACepSaveTester.h"
};

static_assert(offsetof(ACepSaveTester, someInt) == 0x328, "layout");
static_assert(sizeof(ACepSaveTester) == 0x330, "layout");
