#pragma once
// Known fields of AWorldTimeAndConditionsCurFactors (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class AWorldTimeAndConditionsCurFactors {
public:
    uint8 unknown_000[0x350];

#include "methods/AWorldTimeAndConditionsCurFactors.h"
};

static_assert(sizeof(AWorldTimeAndConditionsCurFactors) == 0x350, "layout");
