// address: 0x14046a450
// name: ATS_Manager::BuyUpgradeForConn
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
#include "types/FIntSet.h"

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId(int32 i = -1) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

struct FIndexPair
{
    int32 Key;
    int32 Value;
    int32 NextId;
    int32 HashIndex;
};

struct FUpgradeIndexMap
{
    TSparseStorage<FIndexPair> Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

struct FSetElements;
void DestroySetElements(FSetElements* elements);
void FMemoryFree(void* ptr);
bool CanUseUpgradeInConnection(const FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex);
int32* Unknown_14045a150(FIntSet* set, int32* outId, const int32& value, bool* alreadyInSet);
void Unknown_1402ff420(void* array, int32 oldNum);

static __forceinline const int32* GetAllocation(const FSetHashBuckets& hash)
{
    // UE's inline allocator selects the inline bucket when there is no heap allocation.
    uint64 data = (uint64)hash.Secondary;
    return (const int32*)(data | (-(int64)!data & (uint64)&hash.Inline));
}

static __forceinline void DestroyUpgrade(FTS_ConnectionWorkUpgrade& upgrade)
{
    auto& connections = *reinterpret_cast<FIntSet*>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    if (connections.Hash.Secondary)
        FMemoryFree(connections.Hash.Secondary);
    DestroySetElements(reinterpret_cast<FSetElements*>(&connections.Sparse));
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
}

static __forceinline bool IsAvailable(ATS_Manager& manager, int32 connectionIndex, int32 upgradeIndex)
{
    if (manager.HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= manager.EntConnections.Num)
        return false;

    FTS_ConnectionWorkUpgrade upgrade = manager.GetUpgradeByIndex(upgradeIndex);
    const auto& connection = manager.EntConnections.Data[connectionIndex];
    if (connection.BeeingRaided || connection.RaidedEntranceA || connection.RaidedEntranceB ||
        upgrade.UnlockProgress > connection.DugDistance / connection.TotalDistance ||
        (upgrade.CheckForDistance && connection.DugDistance < upgrade.MinUnlockDistance))
    {
        DestroyUpgrade(upgrade);
        return false;
    }
    bool available = CanUseUpgradeInConnection(upgrade, connectionIndex);
    DestroyUpgrade(upgrade);
    return available;
}

static __forceinline FSetElementId FindId(const FIntSet& set, int32 key)
{
    if (set.Sparse.Elements.Num - set.Sparse.NumFreeIndices)
    {
        for (FSetElementId id = GetAllocation(set.Hash)[key & ((int64)set.HashSize - 1)];
             id.IsValidId(); id = set.Sparse.Elements.Data[id.Index].NextId)
        {
            if (set.Sparse.Elements.Data[id.Index].Value == key)
                return id;
        }
    }
    return FSetElementId();
}

static __forceinline const FIndexPair* FindPair(const FUpgradeIndexMap& map, int32 key)
{
    if (map.Sparse.Elements.Num - map.Sparse.NumFreeIndices)
    {
        for (FSetElementId id = GetAllocation(map.Hash)[key & ((int64)map.HashSize - 1)];
             id.IsValidId(); id = map.Sparse.Elements.Data[id.Index].NextId)
        {
            if (map.Sparse.Elements.Data[id.Index].Key == key)
                return &map.Sparse.Elements.Data[id.Index];
        }
    }
    return nullptr;
}

static __forceinline int32 AddUninitialized(TArray<FTS_UpgradeBuyData>& log)
{
    const int32 index = log.Num;
    if (++log.Num > log.Max)
        Unknown_1402ff420(&log, index);
    return index;
}

static __forceinline bool Use(FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex)
{
    const int32 key = connectionIndex;
    if (!upgrade.Enabled)
        return false;
    if (CanUseUpgradeInConnection(upgrade, connectionIndex) == true)
    {
        if (!upgrade.CanUpgradeBeUsedParallel)
            upgrade.UsingConnectionIndex = key;
        else
        {
            auto& connections = *reinterpret_cast<FIntSet*>(upgrade.WorkingInConnections_raw);
            if (!FindId(connections, key).IsValidId())
            {
                int32 id;
                Unknown_14045a150(&connections, &id, connectionIndex, nullptr);
            }
        }
        return true;
    }
    return false;
}

bool ATS_Manager::BuyUpgradeForConn(int32 connectionIndex, int32 upgradeIndex)
{
    TempDebA = false;
    // NOTE: the game reads the connection before checking the index.
    const auto& connection = EntConnections.Data[connectionIndex];
    TempDebB = !connection.BeeingRaided && !connection.RaidedEntranceA && !connection.RaidedEntranceB;
    bool available = IsAvailable(*this, connectionIndex, upgradeIndex);
    TempDebC = available;
    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num || TempDebB != true || available != true)
        return false;

    const auto& indices = *reinterpret_cast<const FUpgradeIndexMap*>(UpgradesIndex_raw);
    FTS_ConnectionWorkUpgrade& upgrade = AvailableConnectionUpgrades.Data[FindPair(indices, upgradeIndex)->Value];
    TempDebA = CanUseUpgradeInConnection(upgrade, connectionIndex);
    if (TempDebA != true)
        return false;

    bool bought = Use(upgrade, connectionIndex);
    if (bought == true)
    {
        FTS_UpgradeBuyData data;
        data.BuyTime = GetCurrentGameTime();
        data.UpgradeIndex = upgradeIndex;
        auto& log = EntConnections.Data[connectionIndex].UpgradesLog;
        const int32 index = AddUninitialized(log);
        log.Data[index] = data;
        RecalcTunnelsRates();
    }
    return bought;
}
