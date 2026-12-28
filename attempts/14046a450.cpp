// address: 0x14046a450
// name: ATS_Manager::BuyUpgradeForConn
// attempt: 851 of 862 bytes right, 199 of 210 instructions match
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

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

struct FIndexPair { int32 Key; int32 Value; FSetElementId HashNextId; int32 HashIndex; };
struct FIntElement { int32 Value; FSetElementId HashNextId; int32 HashIndex; };

struct FHashAllocation
{
    int32 InlineData[1];
    FSetElementId* SecondaryData;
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
void Unknown_14045a150(void* set, int32* outId, int32* value, bool* alreadyInSet);
void Unknown_1402ff420(void* array, int32 oldNum);

static __forceinline const FSetElementId* GetAllocation(const FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const FSetElementId*>(intA | (maskB & reinterpret_cast<uint64>(hash.InlineData)));
}

namespace
{
struct FUpgradeCopy
{
    FTS_ConnectionWorkUpgrade Value;

    __forceinline FUpgradeCopy(ATS_Manager& manager, int32 index) : Value(manager.GetUpgradeByIndex(index)) {}
    __forceinline ~FUpgradeCopy()
    {
        // The shared upgrade layout stores its TSet<int32> as raw storage.
        auto& connections = *reinterpret_cast<FConnectionIndexSet*>(Value.WorkingInConnections_raw);
        connections.HashSize = 0;
        if (connections.Hash)
            FMemoryFree(connections.Hash);
        DestroySetElements(connections.Elements);
        if (Value.UpgradeName.Text.Data)
            FMemoryFree(Value.UpgradeName.Text.Data);
    }
};
}

static __forceinline bool IsAvailable(ATS_Manager& manager, int32 connectionIndex, int32 upgradeIndex)
{
    if (manager.HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= manager.EntConnections.Num)
        return false;

    FUpgradeCopy copy(manager, upgradeIndex);
    const auto& upgrade = copy.Value;
    if (manager.EntConnections.Data[connectionIndex].BeeingRaided || manager.EntConnections.Data[connectionIndex].RaidedEntranceA || manager.EntConnections.Data[connectionIndex].RaidedEntranceB ||
        upgrade.UnlockProgress > manager.EntConnections.Data[connectionIndex].DugDistance / manager.EntConnections.Data[connectionIndex].TotalDistance ||
        (upgrade.CheckForDistance && manager.EntConnections.Data[connectionIndex].DugDistance < upgrade.MinUnlockDistance))
        return false;
    return CanUseUpgradeInConnection(upgrade, connectionIndex);
}

template <class TElement> static __forceinline FSetElementId FindId(const TSetLayout<TElement>& set, int32 key)
{
    if (set.Elements.Num - set.NumFreeIndices)
    {
        for (FSetElementId id = GetAllocation(set.Hash)[key & ((int64)set.HashSize - 1)]; id.IsValidId(); id = set.Elements.Data[id.Index].HashNextId)
        {
            if (*reinterpret_cast<const int32*>(&set.Elements.Data[id.Index]) == key)
                return id;
        }
    }
    return FSetElementId(-1);
}

static __forceinline const FIndexPair* FindPair(const TSetLayout<FIndexPair>& set, int32 key)
{
    FSetElementId id = FindId(set, key);
    return id.IsValidId() ? &set.Elements.Data[id.Index] : 0;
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
    int32 index = connectionIndex;
    if (!upgrade.Enabled || CanUseUpgradeInConnection(upgrade, connectionIndex) != true)
        return false;
    if (!upgrade.CanUpgradeBeUsedParallel)
    {
        upgrade.UsingConnectionIndex = index;
    }
    else
    {
        auto& connections = *reinterpret_cast<TSetLayout<FIntElement>*>(upgrade.WorkingInConnections_raw);
        if (!FindId(connections, index).IsValidId())
        {
            FSetElementId id;
            Unknown_14045a150(&connections, &id.Index, &connectionIndex, 0);
        }
    }
    return true;
}

bool ATS_Manager::BuyUpgradeForConn(int32 connectionIndex, int32 upgradeIndex)
{
    TempDebA = false;
    TempDebB = !EntConnections.Data[connectionIndex].BeeingRaided && !EntConnections.Data[connectionIndex].RaidedEntranceA &&
               !EntConnections.Data[connectionIndex].RaidedEntranceB;
    bool available = IsAvailable(*this, connectionIndex, upgradeIndex);

    TempDebC = available;
    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num || TempDebB != true || available != true)
        return false;

    const TSetLayout<FIndexPair>& indices = *reinterpret_cast<const TSetLayout<FIndexPair>*>(UpgradesIndex_raw);
    FTS_ConnectionWorkUpgrade& upgrade = AvailableConnectionUpgrades.Data[FindPair(indices, upgradeIndex)->Value];
    TempDebA = CanUseUpgradeInConnection(upgrade, connectionIndex);
    if (TempDebA != true)
        return false;

    bool bought = Use(upgrade, connectionIndex);
    if (bought)
    {
        LogPurchase(*this, connectionIndex, upgradeIndex);
        RecalcTunnelsRates();
    }
    return bought;
}
