#pragma once
#include "core.h"

struct FTriggeredEffectSet {
    FSparseElements Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

static_assert(sizeof(FTriggeredEffectSet) == 0x50 && alignof(FTriggeredEffectSet) == 8);
static_assert(offsetof(FTriggeredEffectSet, Sparse) == 0 && offsetof(FTriggeredEffectSet, Hash) == 0x38);
static_assert(offsetof(FTriggeredEffectSet, HashSize) == 0x48);
