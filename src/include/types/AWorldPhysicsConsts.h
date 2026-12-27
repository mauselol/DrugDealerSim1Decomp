#pragma once
// Known fields of AWorldPhysicsConsts (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AWorldPhysicsConsts {
public:
    uint8 unknown_000[0x328];

#include "methods/AWorldPhysicsConsts.h"
};

static_assert(sizeof(AWorldPhysicsConsts) == 0x328, "layout");
