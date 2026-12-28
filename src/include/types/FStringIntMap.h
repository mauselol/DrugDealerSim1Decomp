#pragma once
#include "core.h"

struct FStringIntMap {
    TSparseStorage<FStringIntEntry> Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

static_assert(sizeof(FStringIntMap) == 0x50 && alignof(FStringIntMap) == 8);
static_assert(offsetof(FStringIntMap, Sparse) == 0 && offsetof(FStringIntMap, Hash) == 0x38);
static_assert(offsetof(FStringIntMap, HashSize) == 0x48);
