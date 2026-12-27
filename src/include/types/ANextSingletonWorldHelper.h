#pragma once
// Known fields of ANextSingletonWorldHelper (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ANextSingletonWorldHelper {
public:
    uint8 unknown_000[0x328];
    bool MasterWorld;                                           // 0x328
    bool validSingleton;                                        // 0x329
    uint8 unknown_32a[0x6];
    class UWorld* tempWorld;                                    // 0x330
    int32 debVal;                                               // 0x338
    uint8 unknown_33c[0x4];

#include "methods/ANextSingletonWorldHelper.h"
};

static_assert(offsetof(ANextSingletonWorldHelper, MasterWorld) == 0x328, "layout");
static_assert(offsetof(ANextSingletonWorldHelper, validSingleton) == 0x329, "layout");
static_assert(offsetof(ANextSingletonWorldHelper, tempWorld) == 0x330, "layout");
static_assert(offsetof(ANextSingletonWorldHelper, debVal) == 0x338, "layout");
static_assert(sizeof(ANextSingletonWorldHelper) == 0x340, "layout");
