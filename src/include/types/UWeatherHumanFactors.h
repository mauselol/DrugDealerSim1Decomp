#pragma once
// Known fields of UWeatherHumanFactors (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UWeatherHumanFactors {
public:
    uint8 unknown_000[0xf0];

#include "methods/UWeatherHumanFactors.h"
};

static_assert(sizeof(UWeatherHumanFactors) == 0xf0, "layout");
