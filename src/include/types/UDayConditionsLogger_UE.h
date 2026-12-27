#pragma once
// Known fields of UDayConditionsLogger_UE (Unreal parent: UObject). To name more, split an unknown_ block.
#include "core.h"

class UDayConditionsLogger_UE {
public:
    uint8 unknown_000[0x28];
    int32 hoursCount;                                           // 0x028
    int32 markupsPerHour;                                       // 0x02c
    int32 commitJumps;                                          // 0x030
    float markupMinuteStep;                                     // 0x034
    float markupHourStep;                                       // 0x038
    uint8 unknown_03c[0x4];
    TArray<float> vals;                                         // 0x040
    TArray<float> calcProgresses;                               // 0x050
    bool commitingMode;                                         // 0x060
    uint8 unknown_061[0x3];
    int32 lastWriteIndex;                                       // 0x064
    int32 firstCommitIndex;                                     // 0x068
    float startCommitVal;                                       // 0x06c
    float endCommitVal;                                         // 0x070
    int32 curWriteIndex;                                        // 0x074
    float tempDebProgress;                                      // 0x078
    float ttIndex;                                              // 0x07c
    float ttIndex1;                                             // 0x080
    float ttIndex2;                                             // 0x084

#include "methods/UDayConditionsLogger_UE.h"
};

static_assert(offsetof(UDayConditionsLogger_UE, hoursCount) == 0x28, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, markupsPerHour) == 0x2c, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, commitJumps) == 0x30, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, markupMinuteStep) == 0x34, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, markupHourStep) == 0x38, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, vals) == 0x40, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, calcProgresses) == 0x50, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, commitingMode) == 0x60, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, lastWriteIndex) == 0x64, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, firstCommitIndex) == 0x68, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, startCommitVal) == 0x6c, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, endCommitVal) == 0x70, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, curWriteIndex) == 0x74, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, tempDebProgress) == 0x78, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, ttIndex) == 0x7c, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, ttIndex1) == 0x80, "layout");
static_assert(offsetof(UDayConditionsLogger_UE, ttIndex2) == 0x84, "layout");
static_assert(sizeof(UDayConditionsLogger_UE) == 0x88, "layout");
