#pragma once
// Known fields of UDayConditionsLoggerComponent (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class UDayConditionsLoggerComponent {
public:
    uint8 unknown_000[0xf0];
    TArray<float> Values;                                       // 0x0f0
    uint8 unknown_100[0x8];

#include "methods/UDayConditionsLoggerComponent.h"
};

static_assert(offsetof(UDayConditionsLoggerComponent, Values) == 0xf0, "layout");
static_assert(sizeof(UDayConditionsLoggerComponent) == 0x108, "layout");
