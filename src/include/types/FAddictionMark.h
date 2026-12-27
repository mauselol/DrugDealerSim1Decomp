#pragma once
// Known fields of FAddictionMark. To name more, split an unknown_ block.
#include "core.h"

struct FAddictionMark {
public:
    uint8 unknown_000[0x1c];
};

static_assert(sizeof(FAddictionMark) == 0x1c, "layout");
