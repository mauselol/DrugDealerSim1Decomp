// address: 0x140479550
// name: Unknown_140479550Class::Unknown_140479550
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
#include "types/FTriggeredEffectSet.h"

void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

static inline void EmptyBits(FAllocationBits& bits, int32 expectedBits)
{
    bits.NumBits = 0;
    if (bits.MaxBits != expectedBits)
    {
        bits.MaxBits = expectedBits;
        ResizeBitArray(&bits, 0);
    }
}

// The parts of Unreal's TSet, each with its own constructor. TBitArray's constructor empties the array once more.
struct FNewArray : TArray<void>
{
    __forceinline FNewArray()
    {
        Data = nullptr;
        Num = 0;
        Max = 0;
    }
};

struct FNewBits : FAllocationBits
{
    __forceinline FNewBits()
    {
        SecondaryData = nullptr;
        NumBits = 0;
        MaxBits = 0;
        EmptyBits(*this, 0);
    }
};

struct FNewBuckets : FSetHashBuckets
{
    __forceinline FNewBuckets() { Secondary = nullptr; }
};

struct FNewSparse
{
    FNewArray Elements;
    FNewBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    __forceinline FNewSparse() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

// The set that 0x1404778a0 returns by value.
struct FOwnedEffectSet
{
    FNewSparse Sparse;
    FNewBuckets Hash;
    int32 HashSize;
    __forceinline FOwnedEffectSet() : HashSize(0) {}
    FOwnedEffectSet(const FOwnedEffectSet& other);
    ~FOwnedEffectSet();
};

static_assert(sizeof(FOwnedEffectSet) == sizeof(FTriggeredEffectSet));

struct Unknown_14047b1a0Class
{
    bool Unknown_14047b1a0(int32 first, int32 second);
    FOwnedEffectSet Unknown_1404778a0(int32 first, int32 second, FOwnedEffectSet fallback);
};

struct Unknown_140479550Class
{
    uint8 unknown_00[0x30];
    Unknown_14047b1a0Class* inner;

    FOwnedEffectSet Unknown_140479550(int32 index);
};

FOwnedEffectSet Unknown_140479550Class::Unknown_140479550(int32 index)
{
    Unknown_14047b1a0Class* map = inner;
    if (map->Unknown_14047b1a0(index, 10))
        return map->Unknown_1404778a0(index, 10, FOwnedEffectSet());
    return FOwnedEffectSet();
}
