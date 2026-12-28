// address: 0x14047aef0
// name: ATS_Manager::GetUpgradeDataReferenced
#include "types/ATS_Manager.h"

// TSet's hash buckets: one inline, or a separate allocation.
struct FHashAllocation
{
    int32 Inline;
    int32* Secondary;                                           // 0x8
};

// Unreal's branchless "secondary allocation, else the inline one".
static inline const int32* GetAllocation(const FHashAllocation& hash)
{
    size_t secondary = (size_t)hash.Secondary;
    size_t useInline = 0 - (size_t)!secondary;
    return (const int32*)(secondary | (useInline & (size_t)&hash.Inline));
}

struct FSetElementId
{
    int32 Index;
};

struct FUpgradeIndexPair
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

// TMap<int32, int32> as stored in UpgradesIndex_raw.
struct FUpgradeIndexMap
{
    FUpgradeIndexPair* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;                                       // 0x34
    FHashAllocation Hash;                                       // 0x38
    int32 HashSize;                                             // 0x48
};

static inline FUpgradeIndexPair* FindUpgradePair(const FUpgradeIndexMap& map, int32 key)
{
    if (map.Num - map.NumFreeIndices != 0)
    {
        for (FSetElementId id = { GetAllocation(map.Hash)[(map.HashSize - 1) & (size_t)key] }; id.Index != -1;
             id.Index = map.Data[id.Index].HashNextId)
        {
            if (map.Data[id.Index].Key == key)
                return &map.Data[id.Index];
        }
    }
    return nullptr;
}

FTS_ConnectionWorkUpgrade& ATS_Manager::GetUpgradeDataReferenced(int32 upgradeIndex)
{
    const FUpgradeIndexMap& map = *reinterpret_cast<const FUpgradeIndexMap*>(UpgradesIndex_raw);
    return AvailableConnectionUpgrades.Data[FindUpgradePair(map, upgradeIndex)->Value];
}
