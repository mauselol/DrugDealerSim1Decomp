// address: 0x14047b1a0
// name: Unknown_14047b1a0Class::Unknown_14047b1a0
// The name is ours, from another solved file, not the game's.
#include "core.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
};

struct FIndexPair
{
    int32 Key;
    int32 Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHashAllocator
{
    FSetElementId InlineData;
    FSetElementId* SecondaryData;
    __forceinline const FSetElementId* GetAllocation() const
    {
        const uint64 a = reinterpret_cast<uint64>(SecondaryData);
        return reinterpret_cast<const FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(&InlineData)));
    }
};

// Layout of a TMap<int32, int32>.
struct FIndexMap
{
    TArray<FIndexPair> Elements;                                // 0x0
    uint8 AllocationFlags[0x20];                                // 0x10
    int32 FirstFreeIndex, NumFreeIndices;                       // 0x30
    FHashAllocator Hash;                                        // 0x38
    int32 HashSize;                                             // 0x48
    uint8 unknown_4c[0x4];

    __forceinline FSetElementId FindId(int32 key) const
    {
        if (Elements.Num - NumFreeIndices)
            for (FSetElementId id = *(Hash.GetAllocation() + (key & (HashSize - 1))); id.Index != -1;
                 id = Elements.Data[id.Index].HashNextId)
                if (Elements.Data[id.Index].Key == key) return id;
        return FSetElementId(-1);
    }
    __forceinline const FIndexPair* Find(int32 key) const
    {
        FSetElementId id = FindId(key);
        if (id.Index != -1) return &Elements.Data[id.Index];
        return 0;
    }
    __forceinline bool Contains(int32 key) const { return FindId(key).Index != -1; }
    __forceinline const int32& operator[](const int32& key) const { return Find(key)->Value; }
};

}

struct Unknown_14047b1a0Class
{
    FIndexMap rows;                                             // 0x0
    TArray<FIndexMap> columns;                                  // 0x50

    bool Unknown_14047b1a0(int32 first, int32 second);
};

bool Unknown_14047b1a0Class::Unknown_14047b1a0(int32 first, int32 second)
{
    if (!rows.Contains(first))
        return false;
    return columns.Data[rows[first]].Contains(second);
}
