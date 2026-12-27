#pragma once
// Known fields of ATrainSegmentSubClass (Unreal parent: ATrainSegmentCode). To name more, split an unknown_ block.
#include "core.h"

class ATrainSegmentSubClass {
public:
    uint8 unknown_000[0x328];
    bool leadSegment;                                           // 0x328
    uint8 unknown_329[0x7];

#include "methods/ATrainSegmentSubClass.h"
};

static_assert(offsetof(ATrainSegmentSubClass, leadSegment) == 0x328, "layout");
static_assert(sizeof(ATrainSegmentSubClass) == 0x330, "layout");
