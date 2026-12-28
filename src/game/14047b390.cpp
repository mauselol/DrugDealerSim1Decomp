// address: 0x14047b390
// name: ATS_Manager::HasUpgradeByIndex
#include "types/ATS_Manager.h"

struct FSetElementId
{
    int32 Index;
};

struct FUpgradeMapElement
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

// Layout of the TMap<int32, int32> stored in UpgradesIndex_raw.
struct FUpgradeMap
{
    TArray<FUpgradeMapElement> Elements;                        // 0x0
    uint8 AllocationFlags[0x20];                                // 0x10
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
    FHashAllocator Hash;                                        // 0x38
    int32 HashSize;                                             // 0x48
};

static inline bool IsValidId(FSetElementId id)
{
    return id.Index != -1;
}

static inline const FSetElementId* GetAllocation(const FHashAllocator& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const FSetElementId*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static inline FSetElementId GetTypedHash(const FUpgradeMap& map, int32 hashIndex)
{
    return GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)];
}

bool ATS_Manager::HasUpgradeByIndex(int32 upgradeIndex)
{
    const FUpgradeMap& map = *reinterpret_cast<const FUpgradeMap*>(UpgradesIndex_raw);
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetTypedHash(map, upgradeIndex); IsValidId(id); id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == upgradeIndex)
                return IsValidId(id);
        }
    }
    return false;
}
