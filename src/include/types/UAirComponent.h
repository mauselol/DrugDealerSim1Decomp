#pragma once
// Known fields of UAirComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UAirComponent {
public:
    uint8 unknown_000[0xf0];
    float airTemp;                                              // 0x0f0
    float airMinTemp;                                           // 0x0f4
    float airMaxTemp;                                           // 0x0f8
    float rainChance;                                           // 0x0fc
    float rainDensity;                                          // 0x100
    float stormChance;                                          // 0x104

#include "methods/UAirComponent.h"
};

static_assert(offsetof(UAirComponent, airTemp) == 0xf0, "layout");
static_assert(offsetof(UAirComponent, airMinTemp) == 0xf4, "layout");
static_assert(offsetof(UAirComponent, airMaxTemp) == 0xf8, "layout");
static_assert(offsetof(UAirComponent, rainChance) == 0xfc, "layout");
static_assert(offsetof(UAirComponent, rainDensity) == 0x100, "layout");
static_assert(offsetof(UAirComponent, stormChance) == 0x104, "layout");
static_assert(sizeof(UAirComponent) == 0x108, "layout");
