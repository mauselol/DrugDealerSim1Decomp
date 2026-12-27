#pragma once
// Known fields of FTS_ConnState. To name more, split an unknown_ block.
#include "core.h"

struct FTS_ConnState {
public:
    int32 ConnectionIndex;                                      // 0x000
    bool FindResult;                                            // 0x004
    uint8 unknown_005[0x3];
    int32 EntIndexA;                                            // 0x008
    int32 EntIndexB;                                            // 0x00c
    bool ValidEntA;                                             // 0x010
    bool ValidEntB;                                             // 0x011
    uint8 unknown_012[0x6];
    FString EntNameA;                                           // 0x018
    FString EntNameB;                                           // 0x028
    FVector EntLocA;                                            // 0x038
    FVector EntLocB;                                            // 0x044
    bool RaidedEntA;                                            // 0x050
    bool RaidedEntB;                                            // 0x051
    uint8 unknown_052[0x2];
    float TotalDistance;                                        // 0x054
    float DugDistance;                                          // 0x058
    float MoneyForDig;                                          // 0x05c
    bool BeeingRaided;                                          // 0x060
    uint8 unknown_061[0x3];
    float RaidedPerc;                                           // 0x064
};

static_assert(offsetof(FTS_ConnState, ConnectionIndex) == 0x0, "layout");
static_assert(offsetof(FTS_ConnState, FindResult) == 0x4, "layout");
static_assert(offsetof(FTS_ConnState, EntIndexA) == 0x8, "layout");
static_assert(offsetof(FTS_ConnState, EntIndexB) == 0xc, "layout");
static_assert(offsetof(FTS_ConnState, ValidEntA) == 0x10, "layout");
static_assert(offsetof(FTS_ConnState, ValidEntB) == 0x11, "layout");
static_assert(offsetof(FTS_ConnState, EntNameA) == 0x18, "layout");
static_assert(offsetof(FTS_ConnState, EntNameB) == 0x28, "layout");
static_assert(offsetof(FTS_ConnState, EntLocA) == 0x38, "layout");
static_assert(offsetof(FTS_ConnState, EntLocB) == 0x44, "layout");
static_assert(offsetof(FTS_ConnState, RaidedEntA) == 0x50, "layout");
static_assert(offsetof(FTS_ConnState, RaidedEntB) == 0x51, "layout");
static_assert(offsetof(FTS_ConnState, TotalDistance) == 0x54, "layout");
static_assert(offsetof(FTS_ConnState, DugDistance) == 0x58, "layout");
static_assert(offsetof(FTS_ConnState, MoneyForDig) == 0x5c, "layout");
static_assert(offsetof(FTS_ConnState, BeeingRaided) == 0x60, "layout");
static_assert(offsetof(FTS_ConnState, RaidedPerc) == 0x64, "layout");
static_assert(sizeof(FTS_ConnState) == 0x68, "layout");
