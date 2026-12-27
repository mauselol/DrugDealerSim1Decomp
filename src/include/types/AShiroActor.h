#pragma once
// Known fields of AShiroActor (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AShiroActor {
public:
    uint8 unknown_000[0x340];

#include "methods/AShiroActor.h"
};

static_assert(sizeof(AShiroActor) == 0x340, "layout");
