// address: 0x14047b1a0
// name: Unknown_14047b1a0Class::Unknown_14047b1a0
// attempt: 21 of 298 bytes right, 35 of 88 instructions match
// The name is ours, from another solved file, not the game's.
#include "core.h"

struct FSetElementId
{
    int32 Index;
};

struct FIndexPair
{
    int32 Key;                                                  // 0x0
    int32 Value;                                                // 0x4
    FSetElementId HashNextId;                                   // 0x8
    int32 HashIndex;                                            // 0xc
};

// Unreal's inline allocator for the hash buckets: one inline slot, or a heap block.
struct FHashAllocator
{
    FSetElementId InlineData;                                   // 0x0
    FSetElementId* SecondaryData;                               // 0x8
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

struct Unknown_14047b1a0Class
{
    FIndexMap rows;                                             // 0x0
    TArray<FIndexMap> columns;                                  // 0x50

    bool Unknown_14047b1a0(int32 first, int32 second);
};

static __forceinline const FSetElementId* GetAllocation(const FHashAllocator& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const FSetElementId*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static __forceinline FSetElementId GetTypedHash(const FIndexMap& map, int32 hashIndex)
{
    return GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)];
}

static __forceinline FSetElementId FindId(const FIndexMap& map, int32 key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetTypedHash(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key)
                return id;
        }
    }
    FSetElementId none = { -1 };
    return none;
}

static __forceinline const FIndexPair* FindPair(const FIndexMap& map, int32 key)
{
    FSetElementId id = FindId(map, key);
    return id.Index != -1 ? &map.Elements.Data[id.Index] : 0;
}

bool Unknown_14047b1a0Class::Unknown_14047b1a0(int32 first, int32 second)
{
    if (!FindPair(rows, first))
        return false;
    return FindId(columns.Data[FindPair(rows, first)->Value], second).Index != -1;
}
