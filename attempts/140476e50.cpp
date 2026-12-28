// address: 0x140476e50
// name: AHumanoidActor::GetCurrentConcentration
// attempt: 129 of 230 bytes right, 37 of 62 instructions match
#include "types/AHumanoidActor.h"

struct FSetElementId { int32 Index; };

struct ConcentrationElement
{
    int32 Key;
    float Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct HashAllocator
{
    FSetElementId InlineHash;
    FSetElementId* Hash;
};

struct ConcentrationMap
{
    TArray<ConcentrationElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    HashAllocator Buckets;
    int32 HashSize;
};

static inline FSetElementId* GetAllocation(const HashAllocator& buckets)
{
    // Unreal picks the heap pointer if there is one, else the inline bucket.
    uint64 inlineAddress = !buckets.Hash ? reinterpret_cast<uint64>(&buckets.InlineHash) : 0;
    return reinterpret_cast<FSetElementId*>(reinterpret_cast<uint64>(buckets.Hash) | inlineAddress);
}

static inline FSetElementId& GetBucket(const ConcentrationMap& map, int32 keyHash)
{
    return GetAllocation(map.Buckets)[keyHash & (map.HashSize - 1)];
}

static inline FSetElementId FindId(const ConcentrationMap& map, const int32& key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetBucket(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key)
                return id;
        }
    }
    return {-1};
}

static inline const ConcentrationMap& AsMap(const uint8* raw)
{
    return *reinterpret_cast<const ConcentrationMap*>(raw);
}

static inline bool Contains(const ConcentrationMap& map, int32 key)
{
    return FindId(map, key).Index != -1;
}

static inline const ConcentrationElement* FindPair(const ConcentrationMap& map, const int32& key)
{
    for (FSetElementId id = GetBucket(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
    {
        if (map.Elements.Data[id.Index].Key == key)
            return &map.Elements.Data[id.Index];
    }
    return nullptr;
}

float AHumanoidActor::GetCurrentConcentration(int32 index)
{
    const ConcentrationMap& map = *reinterpret_cast<const ConcentrationMap*>(curConcetrations_raw);
    if (Contains(map, index))
        return FindPair(map, index)->Value;
    return 0.0f;
}
