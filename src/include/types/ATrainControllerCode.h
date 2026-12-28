#pragma once
// Known fields of ATrainControllerCode (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ATrainControllerCode {
public:
    uint8 unknown_000[0x328];
    class ATrainRealSegment* unknown_328;                       // 0x328 (read as a segment; no known name)
    class ATrainRealSegment* segments[10];                      // 0x330
    class AActor* actorPath;                                    // 0x380
    TSubclassOf<class ATrainRealSegment> leaderBPLeader;        // 0x388
    int32 innerSegmentsSpawn;                                   // 0x390
    uint8 unknown_394[0x4];
    TSubclassOf<class ATrainRealSegment> segmentBPClass;        // 0x398
    float MaxSpeed;                                             // 0x3a0
    float forcePropagation;                                     // 0x3a4
    float frictionForcePropagation;                             // 0x3a8
    float constPMRmultiplier;                                   // 0x3ac
    float stopLength;                                           // 0x3b0
    float MaxDeltaTime;                                         // 0x3b4
    float minInterval;                                          // 0x3b8
    float maxInterval;                                          // 0x3bc
    float loadSimulate;                                         // 0x3c0
    int32 segmentsInit;                                         // 0x3c4
    bool IsRunning;                                             // 0x3c8
    uint8 unknown_3c9[0x1f];
    float slopeAngle;                                           // 0x3e8
    uint8 unknown_3ec[0x4f5c];                                  // 0x3ec
    bool isInitialized;                                         // 0x5348, our name: set by initOnWorld
    uint8 unknown_5349[0x7];                                    // 0x5349
    float forwardEnginePower;                                   // 0x5350, our name: set by calcSingleSegment
    float backwardEnginePower;                                  // 0x5354, our name: set by calcSingleSegment
    uint8 unknown_5358[0x4];                                    // 0x5358
    bool hasForwardPower;                                       // 0x535c, our name: forwardEnginePower > 1.0
    bool hasBackwardPower;                                      // 0x535d, our name: backwardEnginePower > 1.0
    uint8 unknown_535e[0x2];                                    // 0x535e
    float totalWeigth;                                          // 0x5360, our name: spelled as in calcTotalWeigthAndPower
    uint8 unknown_5364[0xc];                                    // 0x5364

#include "methods/ATrainControllerCode.h"
};

static_assert(offsetof(ATrainControllerCode, unknown_328) == 0x328, "layout");
static_assert(offsetof(ATrainControllerCode, segments) == 0x330, "layout");
static_assert(offsetof(ATrainControllerCode, actorPath) == 0x380, "layout");
static_assert(offsetof(ATrainControllerCode, leaderBPLeader) == 0x388, "layout");
static_assert(offsetof(ATrainControllerCode, innerSegmentsSpawn) == 0x390, "layout");
static_assert(offsetof(ATrainControllerCode, segmentBPClass) == 0x398, "layout");
static_assert(offsetof(ATrainControllerCode, MaxSpeed) == 0x3a0, "layout");
static_assert(offsetof(ATrainControllerCode, forcePropagation) == 0x3a4, "layout");
static_assert(offsetof(ATrainControllerCode, frictionForcePropagation) == 0x3a8, "layout");
static_assert(offsetof(ATrainControllerCode, constPMRmultiplier) == 0x3ac, "layout");
static_assert(offsetof(ATrainControllerCode, stopLength) == 0x3b0, "layout");
static_assert(offsetof(ATrainControllerCode, MaxDeltaTime) == 0x3b4, "layout");
static_assert(offsetof(ATrainControllerCode, minInterval) == 0x3b8, "layout");
static_assert(offsetof(ATrainControllerCode, maxInterval) == 0x3bc, "layout");
static_assert(offsetof(ATrainControllerCode, loadSimulate) == 0x3c0, "layout");
static_assert(offsetof(ATrainControllerCode, segmentsInit) == 0x3c4, "layout");
static_assert(offsetof(ATrainControllerCode, IsRunning) == 0x3c8, "layout");
static_assert(offsetof(ATrainControllerCode, slopeAngle) == 0x3e8, "layout");
static_assert(offsetof(ATrainControllerCode, isInitialized) == 0x5348, "layout");
static_assert(offsetof(ATrainControllerCode, forwardEnginePower) == 0x5350, "layout");
static_assert(offsetof(ATrainControllerCode, backwardEnginePower) == 0x5354, "layout");
static_assert(offsetof(ATrainControllerCode, hasForwardPower) == 0x535c, "layout");
static_assert(offsetof(ATrainControllerCode, hasBackwardPower) == 0x535d, "layout");
static_assert(offsetof(ATrainControllerCode, totalWeigth) == 0x5360, "layout");
static_assert(sizeof(ATrainControllerCode) == 0x5370, "layout");
