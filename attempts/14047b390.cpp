// address: 0x14047b390
// name: ATS_Manager::HasUpgradeByIndex
// attempt: 42 of 112 bytes right, 19 of 30 instructions match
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

// Layout of the TMap<int32, int32> stored in UpgradesIndex_raw.
struct FUpgradeMap
{
    TArray<FUpgradeMapElement> Elements;                        // 0x0
    uint8 AllocationFlags[0x20];                                // 0x10
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
    FSetElementId InlineHash;                                   // 0x38
    FSetElementId* Hash;                                        // 0x40
    int32 HashSize;                                             // 0x48
};

bool ATS_Manager::HasUpgradeByIndex(int32 upgradeIndex)
{
    const FUpgradeMap& map = *reinterpret_cast<const FUpgradeMap*>(UpgradesIndex_raw);
    if (map.Elements.Num - map.NumFreeIndices)
    {
        // Unreal's inline allocator combines the heap pointer with a masked inline address.
        uint64 inlineMask = map.Hash ? 0 : ~uint64(0);
        const FSetElementId* hash = reinterpret_cast<const FSetElementId*>(
            reinterpret_cast<uint64>(map.Hash) | (inlineMask & reinterpret_cast<uint64>(&map.InlineHash)));
        FSetElementId id = hash[upgradeIndex & (map.HashSize - 1)];
        while (id.Index != -1)
        {
            const FUpgradeMapElement& element = map.Elements.Data[id.Index];
            if (element.Key == upgradeIndex)
                return id.Index != -1;
            id = element.HashNextId;
        }
    }
    return false;
}
