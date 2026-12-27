#pragma once
// Known fields of UEB_Physical (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_Physical {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float MovementSpeed;                                        // 0x100
    float staminaMultiplier;                                    // 0x104
    float MovementCoordination;                                 // 0x108
    float IrisDisfunction;                                      // 0x10c
    float Seizures;                                             // 0x110
    uint8 unknown_114[0x4];

#include "methods/UEB_Physical.h"
};

static_assert(offsetof(UEB_Physical, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_Physical, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_Physical, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_Physical, MovementSpeed) == 0x100, "layout");
static_assert(offsetof(UEB_Physical, staminaMultiplier) == 0x104, "layout");
static_assert(offsetof(UEB_Physical, MovementCoordination) == 0x108, "layout");
static_assert(offsetof(UEB_Physical, IrisDisfunction) == 0x10c, "layout");
static_assert(offsetof(UEB_Physical, Seizures) == 0x110, "layout");
static_assert(sizeof(UEB_Physical) == 0x118, "layout");
