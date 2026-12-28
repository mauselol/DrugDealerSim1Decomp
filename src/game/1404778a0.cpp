// address: 0x1404778a0
// name: Unknown_14047b1a0Class::Unknown_1404778a0
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: sub_140467110 = 0x140467110
// uses: sub_140466a60 = 0x140466a60
// uses: FMemoryFree = 0x1404ec100
// uses: DestroyEffectSetElements = 0x140465c80
#include "core.h"
#include "types/FTriggeredEffectSet.h"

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

FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from);
void FMemoryFree(void* ptr);
void DestroyEffectSetElements(void* set);

// This by-value result owns its storage; other callers manage it explicitly.
struct FOwnedEffectSet : FTriggeredEffectSet
{
    __forceinline FOwnedEffectSet()
    {
        Sparse.Elements.Data = 0;
        int32& count = Sparse.Elements.Num;
        count = 0;
        Sparse.Elements.Max = 0;
        Sparse.Flags.SecondaryData = 0;
        Sparse.Flags.NumBits = 0;
        Sparse.Flags.MaxBits = 0;
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = 0;
        HashSize = 0;
    }

    __forceinline FOwnedEffectSet(FOwnedEffectSet&& fallback) : FOwnedEffectSet()
    {
        sub_140467110(Sparse, fallback.Sparse);
        if (!fallback.Hash.Secondary)
            Hash.Inline = fallback.Hash.Inline;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        Hash.Secondary = fallback.Hash.Secondary;
        int32*& sourceHash = fallback.Hash.Secondary;
        sourceHash = 0;
        HashSize = fallback.HashSize;
    }

    __forceinline FOwnedEffectSet(const FOwnedEffectSet& value) : FOwnedEffectSet()
    {
        sub_140466a60(this, &value);
    }

    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        int32*& allocation = Hash.Secondary;
        if (allocation)
            FMemoryFree(allocation);
        DestroyEffectSetElements(this);
    }
};

static_assert(sizeof(FOwnedEffectSet) == 0x50 && alignof(FOwnedEffectSet) == 8);

struct Unknown_14047b1a0Class
{
    FIndexMap rows;                                             // 0x0
    TArray<FIndexMap> columns;                                  // 0x50
    uint8 unknown_60[0x50];
    TArray<FOwnedEffectSet> values;                                 // 0xb0

    bool Unknown_14047b1a0(int32 first, int32 second);
    FOwnedEffectSet Unknown_1404778a0(int32 first, int32 second, FOwnedEffectSet fallback);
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

FOwnedEffectSet Unknown_14047b1a0Class::Unknown_1404778a0(int32 first, int32 second, FOwnedEffectSet fallback)
{
    if (!Unknown_14047b1a0(first, second))
        return fallback;
    int32 row = FindPair(rows, first)->Value;
    return values.Data[FindPair(columns.Data[row], second)->Value];
}
