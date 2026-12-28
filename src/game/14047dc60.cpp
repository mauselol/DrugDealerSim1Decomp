// address: 0x14047dc60
// name: ATS_Manager::IsUpgradeBoughtInConn
// uses: DestroySetElements = 0x140465c10
// uses: ATS_Manager::GetUpgradeByIndex = 0x14047ad80
// uses: ATS_Manager::HasUpgradeByIndex = 0x14047b390
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    FSetElementId() {}
    FSetElementId(int32 i) : Index(i) {}
};
}

struct IntSetElement
{
    int32 Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FSetElements
{
    uint8* Data;                                                // 0x0
    int32 Num;                                                  // 0x8
    int32 Max;                                                  // 0xc
    uint8 InlineBits[0x10];                                     // 0x10
    uint32* SecondaryBits;                                      // 0x20
    int32 NumBits;                                              // 0x28
    int32 MaxBits;                                              // 0x2c
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

struct IntSet
{
    FSetElements Elements;                                      // of IntSetElement
    FSetElementId InlineHash;
    FSetElementId* Hash;
    int32 HashSize;
};

void DestroySetElements(FSetElements* elements);
void FMemoryFree(void* ptr);

static inline FSetElementId FindConnection(const IntSet& set, const int32& index)
{
    if (set.Elements.Num - set.Elements.NumFreeIndices)
    {
        // Unreal's inline allocator combines the heap pointer with a masked inline address.
        uint64 inlineMask = set.Hash ? 0 : ~uint64(0);
        const auto* hash = reinterpret_cast<const FSetElementId*>(reinterpret_cast<uint64>(set.Hash) |
            (inlineMask & reinterpret_cast<uint64>(&set.InlineHash)));
        FSetElementId id = hash[index & (set.HashSize - 1)];
        while (id.Index != -1)
        {
            const IntSetElement& element = reinterpret_cast<const IntSetElement*>(set.Elements.Data)[id.Index];
            if (element.Value == index) return id;
            id = element.HashNextId;
        }
    }
    return FSetElementId(-1);
}

static inline bool UsesConnection(const FTS_ConnectionWorkUpgrade& upgrade, const int32& connectionIndex)
{
    if (!upgrade.Enabled) return false;
    if (upgrade.CanUpgradeBeUsedParallel == true)
        return FindConnection(*reinterpret_cast<const IntSet*>(upgrade.WorkingInConnections_raw), connectionIndex).Index != -1;
    return upgrade.UsingConnectionIndex == connectionIndex;
}

bool ATS_Manager::IsUpgradeBoughtInConn(int32 connectionIndex, int32 upgradeIndex)
{
    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num)
        return false;

    FTS_ConnectionWorkUpgrade upgrade = GetUpgradeByIndex(upgradeIndex);
    bool bought = UsesConnection(upgrade, connectionIndex);
    IntSet& connections = *reinterpret_cast<IntSet*>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    if (connections.Hash) FMemoryFree(connections.Hash);
    DestroySetElements(&connections.Elements);
    if (upgrade.UpgradeName.Text.Data) FMemoryFree(upgrade.UpgradeName.Text.Data);
    return bought;
}
