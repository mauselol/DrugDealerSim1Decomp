#pragma once
// Known fields of AHealthTestActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AHealthTestActor {
public:
    uint8 unknown_000[0x328];
    class UHumanoidComponent* humanization;                     // 0x328

#include "methods/AHealthTestActor.h"
};

static_assert(offsetof(AHealthTestActor, humanization) == 0x328, "layout");
static_assert(sizeof(AHealthTestActor) == 0x330, "layout");
