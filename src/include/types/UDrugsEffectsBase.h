#pragma once
// Known fields of UDrugsEffectsBase (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UDrugsEffectsBase {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];

#include "methods/UDrugsEffectsBase.h"
};

static_assert(offsetof(UDrugsEffectsBase, innerType) == 0xf0, "layout");
static_assert(offsetof(UDrugsEffectsBase, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UDrugsEffectsBase, blockCancelEffect) == 0xf8, "layout");
static_assert(sizeof(UDrugsEffectsBase) == 0x100, "layout");
