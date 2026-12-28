// address: 0x140476e50
// name: AHumanoidActor::GetCurrentConcentration
#include "types/AHumanoidActor.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct ConcentrationElement
{
    struct
    {
        int32 Key;
        float Value;
    } Pair;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHash
{
    FSetElementId Inline[2];
    FSetElementId* Secondary;
    // Unreal's inline allocator: the heap pointer if there is one, else the inline buckets.
    __forceinline FSetElementId* GetAllocation() const
    {
        const uint64 a = reinterpret_cast<uint64>(Secondary);
        return reinterpret_cast<FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(Inline)));
    }
};

struct ConcentrationMap
{
    TArray<ConcentrationElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    FHash Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(int32 key) const
    {
        if (Elements.Num - NumFreeIndices)
            for (FSetElementId id = Hash.GetAllocation()[key & (HashSize - 1)]; id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
                if (Elements.Data[id.Index].Pair.Key == key) return id;
        return FSetElementId(-1);
    }
    __forceinline const ConcentrationElement* Find(int32 key) const
    {
        FSetElementId id = FindId(key);
        if (id.IsValidId()) return &Elements.Data[id.Index];
        return 0;
    }
    __forceinline bool Contains(int32 key) const { return FindId(key).IsValidId(); }
    __forceinline float operator[](int32 key) const { return Find(key)->Pair.Value; }
};
}

float AHumanoidActor::GetCurrentConcentration(int32 index)
{
    if (reinterpret_cast<const ConcentrationMap*>(curConcetrations_raw)->Contains(index))
        return (*reinterpret_cast<const ConcentrationMap*>(curConcetrations_raw))[index];
    return 0.0f;
}
