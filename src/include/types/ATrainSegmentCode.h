#pragma once
// Known fields of ATrainSegmentCode (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ATrainSegmentCode {
public:
    uint8 unknown_000[0x328];
    bool leadSegment;                                           // 0x328
    uint8 unknown_329[0x7];

#include "methods/ATrainSegmentCode.h"
};

static_assert(offsetof(ATrainSegmentCode, leadSegment) == 0x328, "layout");
static_assert(sizeof(ATrainSegmentCode) == 0x330, "layout");
