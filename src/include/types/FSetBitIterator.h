#pragma once
#include "core.h"

struct FSetBitIterator {
    int32 WordIndex;
    uint32 Mask;
    const FAllocationBits* Array;
    uint32 UnvisitedBitMask;
    int32 CurrentBitIndex;
    int32 BaseBitIndex;
};

static_assert(sizeof(FSetBitIterator) == 0x20 && alignof(FSetBitIterator) == 8);
static_assert(offsetof(FSetBitIterator, Array) == 8 && offsetof(FSetBitIterator, CurrentBitIndex) == 0x14);
