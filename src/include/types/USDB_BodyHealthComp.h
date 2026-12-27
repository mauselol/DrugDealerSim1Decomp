#pragma once
// Known fields of USDB_BodyHealthComp (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"

class USDB_BodyHealthComp {
public:
    uint8 unknown_000[0xf0];
    class UEB_BodyHealth* MainBodyHealth;                       // 0x0f0
    class UEB_Spirit* Spirit;                                   // 0x0f8
    class UEB_Perception* Perception;                           // 0x100
    class UEB_BrainFunctions* brainFuncs;                       // 0x108
    class UEB_Physical* Physical;                               // 0x110

#include "methods/USDB_BodyHealthComp.h"
};

static_assert(offsetof(USDB_BodyHealthComp, MainBodyHealth) == 0xf0, "layout");
static_assert(offsetof(USDB_BodyHealthComp, Spirit) == 0xf8, "layout");
static_assert(offsetof(USDB_BodyHealthComp, Perception) == 0x100, "layout");
static_assert(offsetof(USDB_BodyHealthComp, brainFuncs) == 0x108, "layout");
static_assert(offsetof(USDB_BodyHealthComp, Physical) == 0x110, "layout");
static_assert(sizeof(USDB_BodyHealthComp) == 0x118, "layout");
