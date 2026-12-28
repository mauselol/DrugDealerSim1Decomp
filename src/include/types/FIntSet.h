#pragma once
#include "core.h"

struct FIntSet {
    TSparseStorage<FIntSetElement> Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

static_assert(sizeof(FIntSet) == 0x50 && alignof(FIntSet) == 8);
static_assert(offsetof(FIntSet, Sparse) == 0 && offsetof(FIntSet, Hash) == 0x38 && offsetof(FIntSet, HashSize) == 0x48);
