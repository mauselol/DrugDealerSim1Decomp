#pragma once
// Known fields of FTS_EntrenceData. To name more, split an unknown_ block.
#include "core.h"

struct FTS_EntrenceData {
public:
    FVector EntrenaceLoc;                                       // 0x000
    uint8 unknown_00c[0x4];
    FString EntrenceName;                                       // 0x010
    int32 EntranceActorIndex;                                   // 0x020
    uint8 unknown_024[0x4];
};

static_assert(offsetof(FTS_EntrenceData, EntrenaceLoc) == 0x0, "layout");
static_assert(offsetof(FTS_EntrenceData, EntrenceName) == 0x10, "layout");
static_assert(offsetof(FTS_EntrenceData, EntranceActorIndex) == 0x20, "layout");
static_assert(sizeof(FTS_EntrenceData) == 0x28, "layout");
