// address: 0x14046a450
// name: ATS_Manager::BuyUpgradeForConn
// attempt: 50 of 862 bytes right, 76 of 210 instructions match
// uses: DestroySetElements = 0x140465c10
// uses: ATS_Manager::GetUpgradeByIndex = 0x14047ad80
// uses: ATS_Manager::HasUpgradeByIndex = 0x14047b390
// uses: CanUseUpgradeInConnection = 0x14047d4d0
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: ATS_Manager::RecalcTunnelsRates = 0x140487d50
// uses: Unknown_14045a150 = 0x14045a150
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FSetElementId { int32 Index; };

struct FIndexPair { int32 Key; int32 Value; FSetElementId HashNextId; int32 HashIndex; };
struct FIntElement { int32 Value; FSetElementId HashNextId; int32 HashIndex; };

struct FHashAllocation
{
    int32 InlineData;
    int32* SecondaryData;
};

template <class TElement> struct TSetLayout
{
    TArray<TElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

struct FConnectionIndexSet
{
    uint8 Elements[0x38];
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void DestroySetElements(void* elements);
void FMemoryFree(void* ptr);
bool CanUseUpgradeInConnection(const FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex);
void Unknown_14045a150(void* set, FSetElementId* outId, int32* value, bool* alreadyInSet);
void Unknown_1402ff420(void* array, int32 oldNum);

static __forceinline const int32* GetAllocation(const FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const int32*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static __forceinline bool IsAvailable(ATS_Manager& manager, int32 connectionIndex, int32 upgradeIndex)
{
    if (manager.HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= manager.EntConnections.Num)
        return false;

    FTS_ConnectionWorkUpgrade upgrade = manager.GetUpgradeByIndex(upgradeIndex);
    bool available;
    if (manager.EntConnections.Data[connectionIndex].BeeingRaided || manager.EntConnections.Data[connectionIndex].RaidedEntranceA || manager.EntConnections.Data[connectionIndex].RaidedEntranceB ||
        upgrade.UnlockProgress > manager.EntConnections.Data[connectionIndex].DugDistance / manager.EntConnections.Data[connectionIndex].TotalDistance ||
        (upgrade.CheckForDistance && manager.EntConnections.Data[connectionIndex].DugDistance < upgrade.MinUnlockDistance))
        available = false;
    else
        available = CanUseUpgradeInConnection(upgrade, connectionIndex);

    // The shared upgrade layout stores its TSet<int32> as raw storage.
    auto& connections = *reinterpret_cast<FConnectionIndexSet*>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    if (connections.Hash)
        FMemoryFree(connections.Hash);
    DestroySetElements(connections.Elements);
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
    return available;
}

template <class TElement> static __forceinline int32 FindIndex(const TSetLayout<TElement>& set, int32 key)
{
    if (set.Elements.Num - set.NumFreeIndices)
    {
        int32 id = GetAllocation(set.Hash)[key & ((int64)set.HashSize - 1)];
        while (id != -1)
        {
            const TElement& element = set.Elements.Data[id];
            if (*reinterpret_cast<const int32*>(&element) == key)
                return id;
            id = element.HashNextId.Index;
        }
    }
    return -1;
}

static __forceinline const FIndexPair* FindPair(const TSetLayout<FIndexPair>& set, int32 key)
{
    if (set.Elements.Num - set.NumFreeIndices)
    {
        for (int32 id = GetAllocation(set.Hash)[key & ((int64)set.HashSize - 1)]; id != -1; id = set.Elements.Data[id].HashNextId.Index)
        {
            if (set.Elements.Data[id].Key == key)
                return &set.Elements.Data[id];
        }
    }
    return 0;
}

static __forceinline void LogPurchase(ATS_Manager& manager, int32 connectionIndex, int32 upgradeIndex)
{
    FTS_UpgradeBuyData data;
    data.BuyTime = manager.GetCurrentGameTime();
    data.UpgradeIndex = upgradeIndex;
    TArray<FTS_UpgradeBuyData>& log = manager.EntConnections.Data[connectionIndex].UpgradesLog;
    int32 index = log.Num++;
    if (log.Num > log.Max)
        Unknown_1402ff420(&log, index);
    log.Data[index] = data;
}

static __forceinline bool Use(FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex)
{
    int32 key = connectionIndex;
    if (!upgrade.Enabled || CanUseUpgradeInConnection(upgrade, connectionIndex) != true)
        return false;
    if (!upgrade.CanUpgradeBeUsedParallel)
    {
        upgrade.UsingConnectionIndex = connectionIndex;
    }
    else
    {
        auto& connections = *reinterpret_cast<TSetLayout<FIntElement>*>(upgrade.WorkingInConnections_raw);
        if (FindIndex(connections, connectionIndex) == -1)
        {
            FSetElementId id;
            Unknown_14045a150(&connections, &id, &key, 0);
        }
    }
    return true;
}

bool ATS_Manager::BuyUpgradeForConn(int32 connectionIndex, int32 upgradeIndex)
{
    TempDebA = false;
    TempDebB = !EntConnections.Data[connectionIndex].BeeingRaided && !EntConnections.Data[connectionIndex].RaidedEntranceA &&
               !EntConnections.Data[connectionIndex].RaidedEntranceB;
    TempDebC = IsAvailable(*this, connectionIndex, upgradeIndex);

    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num || TempDebB != true || TempDebC != true)
        return false;

    const TSetLayout<FIndexPair>& indices = *reinterpret_cast<const TSetLayout<FIndexPair>*>(UpgradesIndex_raw);
    FTS_ConnectionWorkUpgrade& upgrade = AvailableConnectionUpgrades.Data[FindPair(indices, upgradeIndex)->Value];
    TempDebA = CanUseUpgradeInConnection(upgrade, connectionIndex);
    if (TempDebA != true)
        return false;

    bool bought = false;
    if (Use(upgrade, connectionIndex))
    {
        bought = true;
        LogPurchase(*this, connectionIndex, upgradeIndex);
        RecalcTunnelsRates();
    }
    return bought;
}
