#pragma once
// Known fields of USDB_BodyHealth (Unreal parent: UObject). To name more, split an unknown_ block.
#include "core.h"

class USDB_BodyHealth {
public:
    uint8 unknown_000[0x28];
    class UEB_BodyHealth* MainBodyHealth;                       // 0x028
    class UEB_Spirit* Spirit;                                   // 0x030
    class UEB_Perception* Perception;                           // 0x038
    class UEB_BrainFunctions* brainFuncs;                       // 0x040
    class UEB_Physical* Physical;                               // 0x048

#include "methods/USDB_BodyHealth.h"
};

static_assert(offsetof(USDB_BodyHealth, MainBodyHealth) == 0x28, "layout");
static_assert(offsetof(USDB_BodyHealth, Spirit) == 0x30, "layout");
static_assert(offsetof(USDB_BodyHealth, Perception) == 0x38, "layout");
static_assert(offsetof(USDB_BodyHealth, brainFuncs) == 0x40, "layout");
static_assert(offsetof(USDB_BodyHealth, Physical) == 0x48, "layout");
static_assert(sizeof(USDB_BodyHealth) == 0x50, "layout");
