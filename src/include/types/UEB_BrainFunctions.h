#pragma once
// Known fields of UEB_BrainFunctions (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_BrainFunctions {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float Mathematics;                                          // 0x100
    float Navigation;                                           // 0x104
    float Observation;                                          // 0x108
    float Communication;                                        // 0x10c

#include "methods/UEB_BrainFunctions.h"
};

static_assert(offsetof(UEB_BrainFunctions, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_BrainFunctions, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_BrainFunctions, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_BrainFunctions, Mathematics) == 0x100, "layout");
static_assert(offsetof(UEB_BrainFunctions, Navigation) == 0x104, "layout");
static_assert(offsetof(UEB_BrainFunctions, Observation) == 0x108, "layout");
static_assert(offsetof(UEB_BrainFunctions, Communication) == 0x10c, "layout");
static_assert(sizeof(UEB_BrainFunctions) == 0x110, "layout");
