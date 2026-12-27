#pragma once
// Known fields of AActionableActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AActionableActor {
public:
    uint8 unknown_000[0x328];
    int32 innerIndex;                                           // 0x328
    int32 innerSubIndex;                                        // 0x32c

#include "methods/AActionableActor.h"
};

static_assert(offsetof(AActionableActor, innerIndex) == 0x328, "layout");
static_assert(offsetof(AActionableActor, innerSubIndex) == 0x32c, "layout");
static_assert(sizeof(AActionableActor) == 0x330, "layout");
