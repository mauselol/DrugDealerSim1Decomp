#pragma once
// Known fields of UWTACFactorsComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UWTACFactorsComponent {
public:
    uint8 unknown_000[0xf0];
    TArray<float> factorFloats;                                 // 0x0f0
    int32 saveT1;                                               // 0x100
    int32 serializedFloatsObjects;                              // 0x104
    int32 targetFloatsCount;                                    // 0x108
    uint8 unknown_10c[0x1c];
    uint32 allocated;                                           // 0x128
    uint8 unknown_12c[0x39];
    bool fogState;                                              // 0x165
    uint8 unknown_166[0x6];
    bool sunVisibility;                                         // 0x16c
    uint8 unknown_16d[0x3];

#include "methods/UWTACFactorsComponent.h"
};

static_assert(offsetof(UWTACFactorsComponent, factorFloats) == 0xf0, "layout");
static_assert(offsetof(UWTACFactorsComponent, saveT1) == 0x100, "layout");
static_assert(offsetof(UWTACFactorsComponent, serializedFloatsObjects) == 0x104, "layout");
static_assert(offsetof(UWTACFactorsComponent, targetFloatsCount) == 0x108, "layout");
static_assert(offsetof(UWTACFactorsComponent, allocated) == 0x128, "layout");
static_assert(offsetof(UWTACFactorsComponent, fogState) == 0x165, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunVisibility) == 0x16c, "layout");
static_assert(sizeof(UWTACFactorsComponent) == 0x170, "layout");
