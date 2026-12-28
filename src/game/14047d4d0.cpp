// address: 0x14047d4d0
// name: CanUseUpgradeInConnection
// The name is ours, from another solved file, not the game's.
#include "types/FTS_ConnectionWorkUpgrade.h"

struct FHashAllocator
{
    int32 Inline;
    int32 unknown_4;
    int32* Secondary;
};

static inline int32* GetData(const FHashAllocator& hash)
{
    return (int32*)((uint64)hash.Secondary | (-(int64)!hash.Secondary & (uint64)&hash.Inline));
}

// The shared upgrade layout stores its TSet<int32> as raw storage.
struct FConnectionSet
{
    struct FElement { int32 Value; int32 NextId; int32 HashIndex; } * Elements;
    int32 Num;
    int32 Max;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

struct FSetElementId { int32 Index; };

static inline FSetElementId FindId(const FConnectionSet& set, int32 key)
{
    if (set.Num - set.NumFreeIndices != 0)
    {
        int64 bucket = (int64)(set.HashSize - 1) & key;
        int32 id = GetData(set.Hash)[bucket];
        while (id != -1)
        {
            if (set.Elements[id].Value == key)
                return { id };
            id = set.Elements[id].NextId;
        }
    }
    return { -1 };
}

bool CanUseUpgradeInConnection(const FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex)
{
    if (upgrade.Enabled)
    {
        if (upgrade.CanUpgradeBeUsedParallel == true)
            return FindId(*reinterpret_cast<const FConnectionSet*>(upgrade.WorkingInConnections_raw), connectionIndex).Index == -1;
        if (!upgrade.DEARaided)
            return upgrade.UsingConnectionIndex == -1;
    }
    return false;
}
