#pragma once
// Known fields of UHumanoidComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UHumanoidComponent {
public:
    uint8 unknown_000[0xf0];
    class UEB_BodyHealth* bodyHealth;                           // 0x0f0
    class UEB_BodyHealth* bodyHealthRecovery;                   // 0x0f8
    class UEB_Spirit* spiritAttitude;                           // 0x100
    class UEB_Perception* Perception;                           // 0x108
    class UEB_BrainFunctions* brainFuncs;                       // 0x110
    class UEB_Physical* physcials;                              // 0x118
    uint8 inBodySubstances_raw[0x50];  // TSet<UAbsorbedSubstance*>, 0x120
    TArray<class UAbsorbedSubstance*> removedSubstances;         // 0x170
    uint8 addictionList_raw[0x50];  // TMap<AActiveSubstance*, float>, 0x180
    uint8 toleranceList_raw[0x50];  // TMap<AActiveSubstance*, float>, 0x1d0
    class UAbsorbedSubstance* tempCalcFactors;                  // 0x220
    uint8 unknown_228[0x4];
    int32 framesPassed;                                         // 0x22c
    float tickTime;                                             // 0x230
    uint8 unknown_234[0x4];

#include "methods/UHumanoidComponent.h"
};

static_assert(offsetof(UHumanoidComponent, bodyHealth) == 0xf0, "layout");
static_assert(offsetof(UHumanoidComponent, bodyHealthRecovery) == 0xf8, "layout");
static_assert(offsetof(UHumanoidComponent, spiritAttitude) == 0x100, "layout");
static_assert(offsetof(UHumanoidComponent, Perception) == 0x108, "layout");
static_assert(offsetof(UHumanoidComponent, brainFuncs) == 0x110, "layout");
static_assert(offsetof(UHumanoidComponent, physcials) == 0x118, "layout");
static_assert(offsetof(UHumanoidComponent, inBodySubstances_raw) == 0x120, "layout");
static_assert(offsetof(UHumanoidComponent, removedSubstances) == 0x170, "layout");
static_assert(offsetof(UHumanoidComponent, addictionList_raw) == 0x180, "layout");
static_assert(offsetof(UHumanoidComponent, toleranceList_raw) == 0x1d0, "layout");
static_assert(offsetof(UHumanoidComponent, tempCalcFactors) == 0x220, "layout");
static_assert(offsetof(UHumanoidComponent, framesPassed) == 0x22c, "layout");
static_assert(offsetof(UHumanoidComponent, tickTime) == 0x230, "layout");
static_assert(sizeof(UHumanoidComponent) == 0x238, "layout");
