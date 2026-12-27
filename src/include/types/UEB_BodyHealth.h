#pragma once
// Known fields of UEB_BodyHealth (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_BodyHealth {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float nervousSystem;                                        // 0x100
    float digestiveSystem;                                      // 0x104
    float urinaryTract;                                         // 0x108
    float liver;                                                // 0x10c
    float kidneys;                                              // 0x110
    float circulatory;                                          // 0x114
    float respiratory;                                          // 0x118
    float heart;                                                // 0x11c

#include "methods/UEB_BodyHealth.h"
};

static_assert(offsetof(UEB_BodyHealth, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_BodyHealth, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_BodyHealth, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_BodyHealth, nervousSystem) == 0x100, "layout");
static_assert(offsetof(UEB_BodyHealth, digestiveSystem) == 0x104, "layout");
static_assert(offsetof(UEB_BodyHealth, urinaryTract) == 0x108, "layout");
static_assert(offsetof(UEB_BodyHealth, liver) == 0x10c, "layout");
static_assert(offsetof(UEB_BodyHealth, kidneys) == 0x110, "layout");
static_assert(offsetof(UEB_BodyHealth, circulatory) == 0x114, "layout");
static_assert(offsetof(UEB_BodyHealth, respiratory) == 0x118, "layout");
static_assert(offsetof(UEB_BodyHealth, heart) == 0x11c, "layout");
static_assert(sizeof(UEB_BodyHealth) == 0x120, "layout");
