#pragma once
// Known fields of FTS_RaidLog. To name more, split an unknown_ block.
#include "core.h"

struct FTS_RaidLog {
public:
    float Timestamp;                                            // 0x000
    int32 TypeIndex;                                            // 0x004
    int32 IndexA;                                               // 0x008
    int32 IndexB;                                               // 0x00c
    float adtValue;                                             // 0x010
};

static_assert(offsetof(FTS_RaidLog, Timestamp) == 0x0, "layout");
static_assert(offsetof(FTS_RaidLog, TypeIndex) == 0x4, "layout");
static_assert(offsetof(FTS_RaidLog, IndexA) == 0x8, "layout");
static_assert(offsetof(FTS_RaidLog, IndexB) == 0xc, "layout");
static_assert(offsetof(FTS_RaidLog, adtValue) == 0x10, "layout");
static_assert(sizeof(FTS_RaidLog) == 0x14, "layout");
