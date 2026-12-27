#pragma once
// Known fields of UWorldPhysicsComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UWorldPhysicsComponent {
public:
    uint8 unknown_000[0xf0];

#include "methods/UWorldPhysicsComponent.h"
};

static_assert(sizeof(UWorldPhysicsComponent) == 0xf0, "layout");
