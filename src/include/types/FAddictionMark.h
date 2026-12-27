#pragma once
// Known fields of FAddictionMark. To name more, split an unknown_ block.
#include "core.h"

struct FAddictionMark {
public:
    int32 substanceIndex;                                       // 0x00
    float startTime;                                            // 0x04
    float value;                                                // 0x08
    float endTime;                                              // 0x0c
    float sustainTime;                                          // 0x10
    float decayTime;                                            // 0x14
    int32 unknown_18;                                           // 0x18
};

static_assert(offsetof(FAddictionMark, substanceIndex) == 0x00, "layout");
static_assert(offsetof(FAddictionMark, startTime) == 0x04, "layout");
static_assert(offsetof(FAddictionMark, value) == 0x08, "layout");
static_assert(offsetof(FAddictionMark, endTime) == 0x0c, "layout");
static_assert(offsetof(FAddictionMark, sustainTime) == 0x10, "layout");
static_assert(offsetof(FAddictionMark, decayTime) == 0x14, "layout");
static_assert(offsetof(FAddictionMark, unknown_18) == 0x18, "layout");
static_assert(sizeof(FAddictionMark) == 0x1c, "layout");
