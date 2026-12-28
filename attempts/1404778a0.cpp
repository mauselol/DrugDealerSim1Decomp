// address: 0x1404778a0
// name: Unknown_14047b1a0Class::Unknown_1404778a0
// attempt: 10 of 413 bytes right, 95 of 128 instructions match
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: sub_140467110 = 0x140467110
// uses: sub_140466a60 = 0x140466a60
// uses: FMemoryFree = 0x1404ec100
// uses: DestroyEffectSetElements = 0x140465c80
#include "core.h"

struct FSetElementId
{
    int32 Index;
};

struct FIndexPair
{
    int32 Key;                                                  // 0x0
    int32 Value;                                                // 0x4
    FSetElementId HashNextId;                                           // 0x8
    int32 HashIndex;                                            // 0xc
};

// Unreal's inline allocator for the hash buckets: one inline slot, or a heap block.
struct FHashAllocator
{
    FSetElementId InlineData;                                           // 0x0
    FSetElementId* SecondaryData;                                       // 0x8
};

// Layout of a TMap<int32, int32>.
struct FIndexMap
{
    TArray<FIndexPair> Elements;                                // 0x0
    uint8 AllocationFlags[0x20];                                // 0x10
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
    FHashAllocator Hash;                                        // 0x38
    int32 HashSize;                                             // 0x48
    uint8 unknown_4c[0x4];
};


void sub_140467110(void* to, void* from);
void sub_140466a60(void* to, const void* from);
void FMemoryFree(void* ptr);
void DestroyEffectSetElements(void* set);

struct Unknown_Set
{
    TArray<FIndexPair> Elements;                                // 0x0
    uint8 inlineFlags[0x10];                                    // 0x10
    void* secondaryFlags;                                       // 0x20
    int32 NumBits;                                              // 0x28
    int32 MaxBits;                                              // 0x2c
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
    int32 inlineHash;                                           // 0x38
    void* heapHash;                                             // 0x40
    int32 HashSize;                                             // 0x48
    uint8 unknown_4c[0x4];
};

static __forceinline void Init(Unknown_Set* set)
{
    set->Elements.Data = 0;
    set->Elements.Num = 0;
    set->Elements.Max = 0;
    set->secondaryFlags = 0;
    set->NumBits = 0;
    set->MaxBits = 0;
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    set->heapHash = 0;
    set->HashSize = 0;
}

static __forceinline void Destroy(Unknown_Set* set)
{
    set->HashSize = 0;
    if (set->heapHash)
        FMemoryFree(set->heapHash);
    DestroyEffectSetElements(set);
}
struct Unknown_14047b1a0Class
{
    FIndexMap rows;                                             // 0x0
    TArray<FIndexMap> columns;                                  // 0x50
    uint8 unknown_60[0x50];
    TArray<Unknown_Set> values;                                 // 0xb0

    bool Unknown_14047b1a0(int32 first, int32 second);
    Unknown_Set* Unknown_1404778a0(Unknown_Set* result, int32 first, int32 second, Unknown_Set* fallback);
};

static inline const FSetElementId* GetAllocation(const FHashAllocator& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const FSetElementId*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static inline FSetElementId GetTypedHash(const FIndexMap& map, int32 hashIndex)
{
    return GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)];
}

static inline const FIndexPair* FindPair(const FIndexMap& map, int32 key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetTypedHash(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key)
                return &map.Elements.Data[id.Index];
        }
    }
    return 0;
}


// The hidden result pointer and the by-value fallback are written out: a class with constructors and a
// destructor would emit them as separate functions, which a solved file may not define.
Unknown_Set* Unknown_14047b1a0Class::Unknown_1404778a0(Unknown_Set* result, int32 first, int32 second,
                                                       Unknown_Set* fallback)
{
    if (!Unknown_14047b1a0(first, second))
    {
        Init(result);
        sub_140467110(result, fallback);
        if (!fallback->heapHash)
            result->inlineHash = fallback->inlineHash;
        if (result->heapHash)
            FMemoryFree(result->heapHash);
        result->heapHash = fallback->heapHash;
        fallback->heapHash = 0;
        result->HashSize = fallback->HashSize;
    }
    else
    {
        int32 row = FindPair(rows, first)->Value;
        const Unknown_Set* value = &values.Data[FindPair(columns.Data[row], second)->Value];
        Init(result);
        sub_140466a60(result, value);
    }
    Destroy(fallback);
    return result;
}
