#pragma once
// Known fields of UEB_Spirit (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_Spirit {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float Afraid;                                               // 0x100
    float Agrresive;                                            // 0x104
    float Sad;                                                  // 0x108
    float Happy;                                                // 0x10c
    float Calm;                                                 // 0x110
    float Enraged;                                              // 0x114

#include "methods/UEB_Spirit.h"
};

static_assert(offsetof(UEB_Spirit, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_Spirit, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_Spirit, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_Spirit, Afraid) == 0x100, "layout");
static_assert(offsetof(UEB_Spirit, Agrresive) == 0x104, "layout");
static_assert(offsetof(UEB_Spirit, Sad) == 0x108, "layout");
static_assert(offsetof(UEB_Spirit, Happy) == 0x10c, "layout");
static_assert(offsetof(UEB_Spirit, Calm) == 0x110, "layout");
static_assert(offsetof(UEB_Spirit, Enraged) == 0x114, "layout");
static_assert(sizeof(UEB_Spirit) == 0x118, "layout");
