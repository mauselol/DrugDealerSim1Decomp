#pragma once
// Known fields of UShiroBlueprint (Unreal parent: UBlueprintFunctionLibrary). To name more, split an unknown_ block.
#include "core.h"

class UShiroBlueprint {
public:
    uint8 unknown_000[0x28];

#include "methods/UShiroBlueprint.h"
};

static_assert(sizeof(UShiroBlueprint) == 0x28, "layout");
