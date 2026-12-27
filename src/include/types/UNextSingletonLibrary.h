#pragma once
// Known fields of UNextSingletonLibrary (Unreal parent: UBlueprintFunctionLibrary). To name more, split an unknown_ block.
#include "core.h"

class UNextSingletonLibrary {
public:
    uint8 unknown_000[0x28];

#include "methods/UNextSingletonLibrary.h"
};

static_assert(sizeof(UNextSingletonLibrary) == 0x28, "layout");
