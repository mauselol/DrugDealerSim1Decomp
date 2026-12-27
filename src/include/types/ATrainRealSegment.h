#pragma once
// Known fields of ATrainRealSegment (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ATrainRealSegment {
public:
    uint8 unknown_000[0x328];
    float weigth;                                               // 0x328
    float loadWeigth;                                           // 0x32c
    bool isCargo;                                               // 0x330
    bool hasEngine;                                             // 0x331
    uint8 unknown_332[0x2];
    float enginePower;                                          // 0x334
    bool backwardDirectionEngine;                               // 0x338
    uint8 unknown_339[0x3];
    float axleLength;                                           // 0x33c
    float axleWide;                                             // 0x340
    float modelLength;                                          // 0x344
    float modelWidth;                                           // 0x348
    float lastAngle;                                            // 0x34c
    class UStaticMeshComponent* TrainSegmentMesh;               // 0x350

#include "methods/ATrainRealSegment.h"
};

static_assert(offsetof(ATrainRealSegment, weigth) == 0x328, "layout");
static_assert(offsetof(ATrainRealSegment, loadWeigth) == 0x32c, "layout");
static_assert(offsetof(ATrainRealSegment, isCargo) == 0x330, "layout");
static_assert(offsetof(ATrainRealSegment, hasEngine) == 0x331, "layout");
static_assert(offsetof(ATrainRealSegment, enginePower) == 0x334, "layout");
static_assert(offsetof(ATrainRealSegment, backwardDirectionEngine) == 0x338, "layout");
static_assert(offsetof(ATrainRealSegment, axleLength) == 0x33c, "layout");
static_assert(offsetof(ATrainRealSegment, axleWide) == 0x340, "layout");
static_assert(offsetof(ATrainRealSegment, modelLength) == 0x344, "layout");
static_assert(offsetof(ATrainRealSegment, modelWidth) == 0x348, "layout");
static_assert(offsetof(ATrainRealSegment, lastAngle) == 0x34c, "layout");
static_assert(offsetof(ATrainRealSegment, TrainSegmentMesh) == 0x350, "layout");
static_assert(sizeof(ATrainRealSegment) == 0x358, "layout");
