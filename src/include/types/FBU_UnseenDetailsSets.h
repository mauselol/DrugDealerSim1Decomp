#pragma once
// Known fields of FBU_UnseenDetailsSets. To name more, split an unknown_ block.
#include "core.h"

struct FBU_UnseenDetailsSets {
public:
    FString SetName;                                            // 0x000
    int32 LastSeenLevel;                                        // 0x010
    int32 NewLevels;                                            // 0x014
};

static_assert(offsetof(FBU_UnseenDetailsSets, SetName) == 0x0, "layout");
static_assert(offsetof(FBU_UnseenDetailsSets, LastSeenLevel) == 0x10, "layout");
static_assert(offsetof(FBU_UnseenDetailsSets, NewLevels) == 0x14, "layout");
static_assert(sizeof(FBU_UnseenDetailsSets) == 0x18, "layout");
