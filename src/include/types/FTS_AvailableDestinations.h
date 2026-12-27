#pragma once
// Known fields of FTS_AvailableDestinations. To name more, split an unknown_ block.
#include "core.h"

struct FTS_AvailableDestinations {
public:
    int32 StartEntrenceIndex;                                   // 0x000
    int32 EndEntrenceIndex;                                     // 0x004
    float TunnelLength;                                         // 0x008
};

static_assert(offsetof(FTS_AvailableDestinations, StartEntrenceIndex) == 0x0, "layout");
static_assert(offsetof(FTS_AvailableDestinations, EndEntrenceIndex) == 0x4, "layout");
static_assert(offsetof(FTS_AvailableDestinations, TunnelLength) == 0x8, "layout");
static_assert(sizeof(FTS_AvailableDestinations) == 0xc, "layout");
