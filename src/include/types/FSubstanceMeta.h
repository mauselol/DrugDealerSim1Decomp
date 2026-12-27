#pragma once
// Known fields of FSubstanceMeta. To name more, split an unknown_ block.
#include "core.h"

struct FSubstanceMeta {
public:
    int32 substanceIndex;                                       // 0x000
    float takeDayFloatTime;                                     // 0x004
    float takenPower;                                           // 0x008
    float endEffectTime;                                        // 0x00c
    float recoveryOffset;                                       // 0x010
    float recoveryTime;                                         // 0x014
};

static_assert(offsetof(FSubstanceMeta, substanceIndex) == 0x0, "layout");
static_assert(offsetof(FSubstanceMeta, takeDayFloatTime) == 0x4, "layout");
static_assert(offsetof(FSubstanceMeta, takenPower) == 0x8, "layout");
static_assert(offsetof(FSubstanceMeta, endEffectTime) == 0xc, "layout");
static_assert(offsetof(FSubstanceMeta, recoveryOffset) == 0x10, "layout");
static_assert(offsetof(FSubstanceMeta, recoveryTime) == 0x14, "layout");
static_assert(sizeof(FSubstanceMeta) == 0x18, "layout");
