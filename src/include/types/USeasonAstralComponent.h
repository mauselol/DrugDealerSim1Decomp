#pragma once
// Known fields of USeasonAstralComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class USeasonAstralComponent {
public:
    uint8 unknown_000[0xf0];
    class AAstralProfile* manipulationAstralObject;             // 0x0f0
    float orbitToSurfaceAngle;                                  // 0x0f8
    float baseDistance;                                         // 0x0fc
    float sunHours;                                             // 0x100
    float sunHourCenter;                                        // 0x104

#include "methods/USeasonAstralComponent.h"
};

static_assert(offsetof(USeasonAstralComponent, manipulationAstralObject) == 0xf0, "layout");
static_assert(offsetof(USeasonAstralComponent, orbitToSurfaceAngle) == 0xf8, "layout");
static_assert(offsetof(USeasonAstralComponent, baseDistance) == 0xfc, "layout");
static_assert(offsetof(USeasonAstralComponent, sunHours) == 0x100, "layout");
static_assert(offsetof(USeasonAstralComponent, sunHourCenter) == 0x104, "layout");
static_assert(sizeof(USeasonAstralComponent) == 0x108, "layout");
