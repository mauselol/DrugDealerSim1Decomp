#pragma once
// Known fields of UDdsSteamHelpersFunctionLibrary (Unreal parent: UBlueprintFunctionLibrary). To name more, split an unknown_ block.
#include "core.h"

class UDdsSteamHelpersFunctionLibrary {
public:
    uint8 unknown_000[0x28];

#include "methods/UDdsSteamHelpersFunctionLibrary.h"
};

static_assert(sizeof(UDdsSteamHelpersFunctionLibrary) == 0x28, "layout");
