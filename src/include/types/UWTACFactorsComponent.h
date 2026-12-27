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
    float sunOrbit;                                             // 0x12c
    float sunOrbitAngle;                                        // 0x130
    float sunOrbitDistance;                                     // 0x134
    float sunLumens;                                            // 0x138
    float brightnessLevel;                                      // 0x13c
    float moonOrbit;                                            // 0x140
    float moonOrbitAngle;                                       // 0x144
    float orbitPhase;                                           // 0x148
    float atmosphereSunReflections;                             // 0x14c
    float sunPower;                                             // 0x150
    float starsIntensity;                                       // 0x154
    float rainValue;                                            // 0x158
    float cloudsLevel;                                          // 0x15c
    float sunRaysAngle;                                         // 0x160
    bool isRaining;                                             // 0x164
    bool fogState;                                              // 0x165
    uint8 unknown_166[0x2];
    float fogLevel;                                             // 0x168
    bool sunVisibility;                                         // 0x16c
    uint8 unknown_16d[0x3];

#include "methods/UWTACFactorsComponent.h"
};

static_assert(offsetof(UWTACFactorsComponent, factorFloats) == 0xf0, "layout");
static_assert(offsetof(UWTACFactorsComponent, saveT1) == 0x100, "layout");
static_assert(offsetof(UWTACFactorsComponent, serializedFloatsObjects) == 0x104, "layout");
static_assert(offsetof(UWTACFactorsComponent, targetFloatsCount) == 0x108, "layout");
static_assert(offsetof(UWTACFactorsComponent, allocated) == 0x128, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunOrbit) == 0x12c, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunOrbitAngle) == 0x130, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunOrbitDistance) == 0x134, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunLumens) == 0x138, "layout");
static_assert(offsetof(UWTACFactorsComponent, brightnessLevel) == 0x13c, "layout");
static_assert(offsetof(UWTACFactorsComponent, moonOrbit) == 0x140, "layout");
static_assert(offsetof(UWTACFactorsComponent, moonOrbitAngle) == 0x144, "layout");
static_assert(offsetof(UWTACFactorsComponent, orbitPhase) == 0x148, "layout");
static_assert(offsetof(UWTACFactorsComponent, atmosphereSunReflections) == 0x14c, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunPower) == 0x150, "layout");
static_assert(offsetof(UWTACFactorsComponent, starsIntensity) == 0x154, "layout");
static_assert(offsetof(UWTACFactorsComponent, rainValue) == 0x158, "layout");
static_assert(offsetof(UWTACFactorsComponent, cloudsLevel) == 0x15c, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunRaysAngle) == 0x160, "layout");
static_assert(offsetof(UWTACFactorsComponent, isRaining) == 0x164, "layout");
static_assert(offsetof(UWTACFactorsComponent, fogState) == 0x165, "layout");
static_assert(offsetof(UWTACFactorsComponent, fogLevel) == 0x168, "layout");
static_assert(offsetof(UWTACFactorsComponent, sunVisibility) == 0x16c, "layout");
static_assert(sizeof(UWTACFactorsComponent) == 0x170, "layout");
