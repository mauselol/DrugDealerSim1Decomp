#pragma once
// Known fields of UWeatherHumanSense (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UWeatherHumanSense {
public:
    uint8 unknown_000[0xf0];

#include "methods/UWeatherHumanSense.h"
};

static_assert(sizeof(UWeatherHumanSense) == 0xf0, "layout");
