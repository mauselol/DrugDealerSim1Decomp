// address: 0x1404718e0
// name: ATS_Manager::CreateUpgradesIndex
// attempt: 237 of 366 bytes right, 77 of 101 instructions match
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: Emplace = 0x14045b750
#include "types/ATS_Manager.h"

struct FIndexElement
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FIndexBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FIndexHash
{
    int32 Inline;
    int32* Secondary;
};

struct FIndexMap
{
    FIndexElement* Data;
    int32 Num;
    int32 Max;
    FIndexBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FIndexHash Hash;
    int32 HashSize;
};

struct FIndexPair
{
    const int32* Key;
    const int32* Value;
};

void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FIndexBits* bits, int32 prevMax);
void Emplace(FIndexMap* map, int32* outId, const FIndexPair* pair, bool* alreadyInSet);

static inline int32* GetAllocation(FIndexHash* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((inlineMask & (uint64)&hash->Inline) | (uint64)hash->Secondary);
}

static inline int32& Bucket(FIndexMap* map, int32 i)
{
    return GetAllocation(&map->Hash)[i & (map->HashSize - 1)];
}

static inline void Reset(FIndexMap* map)
{
    map->Num = 0;
    if (map->Max != 0)
        ResizeSetElements(map, 0);
    FIndexBits* bits = &map->Flags;
    map->FirstFreeIndex = -1;
    map->NumFreeIndices = 0;
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
    for (int32 i = 0, count = map->HashSize; i < count; ++i)
        Bucket(map, i) = -1;
}

static inline int32 FindId(FIndexMap* map, int32 key)
{
    if (map->Num - map->NumFreeIndices != 0)
    {
        for (int32 id = GetAllocation(&map->Hash)[key & ((int64)map->HashSize - 1)]; id != -1; id = map->Data[id].HashNextId)
        {
            if (map->Data[id].Key == key)
                return id;
        }
    }
    return -1;
}

void ATS_Manager::CreateUpgradesIndex()
{
    FIndexMap* map = (FIndexMap*)UpgradesIndex_raw;
    Reset(map);
    if (AvailableConnectionUpgrades.Num < 1)
        return;
    int32 index = 0;
    for (const FTS_ConnectionWorkUpgrade& upgrade : AvailableConnectionUpgrades)
    {
        if (FindId(map, upgrade.UpgradeIndex) == -1)
        {
            FIndexPair pair = { &upgrade.UpgradeIndex, &index };
            int32 id;
            Emplace(map, &id, &pair, nullptr);
        }
        ++index;
    }
}
