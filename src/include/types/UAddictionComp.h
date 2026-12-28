#pragma once
// Known fields of UAddictionComp (Unreal parent: UActorComponent). To name more, split an unknown_ block.
#include "core.h"
#include "types/FAddictionMark.h"

class UAddictionComp {
public:
    uint8 unknown_000[0xf0];
    bool autoCleanup;                                           // 0x0f0
    uint8 unknown_0f1[0x7];
    TArray<FAddictionMark> AddictionData;                       // 0x0f8
    int32 saveDataStart;                                        // 0x108
    int32 saveDataStride;                                       // 0x10c

#include "methods/UAddictionComp.h"
};

static_assert(offsetof(UAddictionComp, autoCleanup) == 0xf0, "layout");
static_assert(offsetof(UAddictionComp, AddictionData) == 0xf8, "layout");
static_assert(offsetof(UAddictionComp, saveDataStart) == 0x108, "layout");
static_assert(offsetof(UAddictionComp, saveDataStride) == 0x10c, "layout");
static_assert(sizeof(UAddictionComp) == 0x110, "layout");
