// address: 0x14047ad80
// name: ATS_Manager::GetUpgradeByIndex
// uses: FStringCopyConstruct = 0x14024f5d0
// uses: Unknown_140466800 = 0x140466800
#include "types/ATS_Manager.h"

// The game copy constructs the string and the set, which the shared type holds as plain data,
// so the members are copied one by one.
struct FIntSet
{
    int32* Data;
    int32 Num;
    int32 Max;
    uint8 InlineFlags[0x10];
    void* SecondaryFlags;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    uint8 InlineHash[0x8];
    void* SecondaryHash;
    int32 HashSize;
};

void FStringCopyConstruct(FString* out, const FString& source);
FIntSet* Unknown_140466800(FIntSet* to, const FIntSet* from);

static __forceinline void CopyUpgrade(FTS_ConnectionWorkUpgrade& out, const FTS_ConnectionWorkUpgrade& in)
{
    out.calcDigSpeed = in.calcDigSpeed;
    out.UpgradeIndex = in.UpgradeIndex;
    out.forceBuild = in.forceBuild;
    FStringCopyConstruct(&out.UpgradeName, in.UpgradeName);
    out.UpgradePrice = in.UpgradePrice;
    out.UpgradePriceForAlreadyDugMeter = in.UpgradePriceForAlreadyDugMeter;
    out.UnlockProgress = in.UnlockProgress;
    out.CheckForDistance = in.CheckForDistance;
    out.MinUnlockDistance = in.MinUnlockDistance;
    out.AdditionalWorkersCount = in.AdditionalWorkersCount;
    out.AdditionalWorkersEfficiency = in.AdditionalWorkersEfficiency;
    out.AdditionalCostPerHour = in.AdditionalCostPerHour;
    out.AdditionalCostPerMeter = in.AdditionalCostPerMeter;
    out.DEARaidSeekSpeedFactor = in.DEARaidSeekSpeedFactor;
    out.WorkersWalkSpeedFactor = in.WorkersWalkSpeedFactor;
    out.WorkProlongFactor = in.WorkProlongFactor;
    out.CanUpgradeBeUsedParallel = in.CanUpgradeBeUsedParallel;
    out.CanUpgradeBeCancelled = in.CanUpgradeBeCancelled;
    out.DEARaided = in.DEARaided;
    out.DEARecoveryPossible = in.DEARecoveryPossible;
    out.DEARecoveryCost = in.DEARecoveryCost;
    out.Enabled = in.Enabled;
    out.UsingConnectionIndex = in.UsingConnectionIndex;

    FIntSet& set = *reinterpret_cast<FIntSet*>(out.WorkingInConnections_raw);
    set.Data = 0;
    set.Num = 0;
    set.Max = 0;
    set.SecondaryFlags = 0;
    set.NumBits = 0;
    set.MaxBits = 0;
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
    set.SecondaryHash = 0;
    set.HashSize = 0;
    Unknown_140466800(&set, reinterpret_cast<const FIntSet*>(in.WorkingInConnections_raw));
}

struct FSetElementId
{
    int32 Index;
};

struct FIndexPair
{
    int32 Key;
    int32 Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHashAllocation
{
    int32 InlineData;
    int32* SecondaryData;
};

// Layout of a TMap<int32, int32>.
struct FIndexMap
{
    TArray<FIndexPair> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

static __forceinline const int32* GetAllocation(const FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const int32*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static __forceinline FSetElementId GetTypedHash(const FIndexMap& map, int32 key)
{
    FSetElementId id;
    id.Index = GetAllocation(map.Hash)[key & ((int64)map.HashSize - 1)];
    return id;
}

static __forceinline const FIndexPair* FindPair(const FIndexMap& map, int32 key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetTypedHash(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key)
                return &map.Elements.Data[id.Index];
        }
    }
    return 0;
}

FTS_ConnectionWorkUpgrade ATS_Manager::GetUpgradeByIndex(int32 upgradeIndex)
{
    const FIndexMap& indices = *reinterpret_cast<const FIndexMap*>(UpgradesIndex_raw);
    FTS_ConnectionWorkUpgrade result;
    CopyUpgrade(result, AvailableConnectionUpgrades.Data[FindPair(indices, upgradeIndex)->Value]);
    return result;
}
