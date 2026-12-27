#pragma once
// Known fields of UAbsorbedSubstancesComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UAbsorbedSubstancesComponent {
public:
    uint8 unknown_000[0xf0];

#include "methods/UAbsorbedSubstancesComponent.h"
};

static_assert(sizeof(UAbsorbedSubstancesComponent) == 0xf0, "layout");
