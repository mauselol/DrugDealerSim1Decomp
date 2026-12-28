// address: 0x140470be0
// name: ATS_Manager::ConnectionRaided
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FStringResize = 0x140246870
// uses: ATS_Manager::LogRaidAction = 0x14047e2d0
// uses: Unknown_140489e50 = 0x140489e50
// uses: TArrayRaidLogResizeGrow = 0x14048ba90
// uses: ATS_Manager::StartDEARaid = 0x14048f5e0
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
// uses: ATS_Manager::ValidateActorIndex = 0x140493dd0
// uses: sub_1404ac320 = 0x1404ac320
// uses: ATS_Manager::PrintRaidMessage = 0x1404acc50
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
// uses: Unknown_141e3e440 = 0x141e3e440
#include "types/ATS_Manager.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void* FMemoryCopy(void* dst, const wchar_t* src, int32 size);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const wchar_t* src, uint64 size);
void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum);
void FMemoryFree(void* ptr);
float Unknown_141e3e440(float a, float b);
void sub_1404ac320(ATS_Manager* manager, int32 connectionIndex);

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 index) : Index(index) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct FHashAllocator
{
    int32 Inline[2];
    FSetElementId* Secondary;
    __forceinline FSetElementId* GetAllocation() const
    {
        uint64 data = (uint64)Secondary;
        return (FSetElementId*)(data | (-(int64)!data & (uint64)Inline));
    }
};
}

struct FIntSet
{
    struct FElement { int32 Value; FSetElementId NextId; int32 HashIndex; } * Elements;
    int32 Num;
    int32 Max;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

int32 Unknown_140489e50(FIntSet* set, int32 key);

static __forceinline FSetElementId FindId(const FIntSet& set, int32 key)
{
    if (set.Num - set.NumFreeIndices)
    {
        for (FSetElementId id = set.Hash.GetAllocation()[key & ((int64)set.HashSize - 1)]; id.IsValidId(); id = set.Elements[id.Index].NextId)
            if (set.Elements[id.Index].Value == key)
                return id;
    }
    return FSetElementId(-1);
}

static __forceinline bool Contains(const FIntSet& set, int32 index)
{
    return FindId(set, index).IsValidId();
}

static __forceinline void Disconnect(FTS_ConnectionWorkUpgrade& upgrade, int32 index)
{
    if (!upgrade.CanUpgradeBeUsedParallel)
        upgrade.UsingConnectionIndex = -1;
    else if (FindId(*(FIntSet*)upgrade.WorkingInConnections_raw, index).IsValidId())
        Unknown_140489e50((FIntSet*)upgrade.WorkingInConnections_raw, index);
}

static inline void InitUndefinedName(FString* name)
{
    name->Text.Data = 0;
    name->Text.Num = 11;
    name->Text.Max = 0;
    TArrayWCharResizeGrow(&name->Text, 0);
    FMemoryCopy(name->Text.Data, L"Undefinded", 22);
}

static inline void CopyFString(FString* dst, const FString* src)
{
    if (dst == src)
        return;
    int32 num = src->Text.Num;
    const wchar_t* data = src->Text.Data;
    int32 oldMax = dst->Text.Max;
    dst->Text.Num = num;
    if (num == 0 && oldMax == 0)
    {
        dst->Text.Max = 0;
        return;
    }
    FStringResize(&dst->Text, num, oldMax);
    FMemoryMove(dst->Text.Data, data, (uint64)num + (uint64)num);
}

static __forceinline void LoseUpgrade(ATS_Manager* manager, FTS_ConnectionWorkUpgrade& upgrade,
                               float gameTime, int32 type, int32 connectionIndex)
{
    upgrade.DEARaided = true;
    FTS_RaidLog entry;
    entry.Timestamp = gameTime;
    entry.TypeIndex = type;
    entry.IndexA = connectionIndex;
    entry.IndexB = upgrade.UpgradeIndex;
    entry.adtValue = 0;
    auto& log = manager->RaidLog;
    int32 index = log.Num++;
    if (log.Num > log.Max)
        TArrayRaidLogResizeGrow(&log, index);
    log.Data[index] = entry;
    ++manager->LastRaidUpgradeLoss;
}

static inline bool AlreadyRaided(const TArray<int32>& entrances, int32 index)
{
    for (const int32& raided : entrances)
        if (raided == index)
            return true;
    return false;
}

void ATS_Manager::ConnectionRaided(int32 connectionIndex, float startTime, float gameTime, int32 depth)
{
    int32 a = EntConnections.Data[connectionIndex].EntIndexA;
    int32 b = EntConnections.Data[connectionIndex].EntIndexB;
    FString nameA, nameB;
    InitUndefinedName(&nameA);
    InitUndefinedName(&nameB);
    if (ValidateActorIndex(a) == true)
    {
        int32 index = TranslateActorToDataIndex(a);
        CopyFString(&nameA, &EntrencesData.Data[index].EntrenceName);
    }
    if (ValidateActorIndex(b) == true)
    {
        int32 index = TranslateActorToDataIndex(b);
        CopyFString(&nameB, &EntrencesData.Data[index].EntrenceName);
    }
    PrintRaidMessage(1, 0, nameA, nameB);
    LogRaidAction(gameTime, 4, a, b, (float)connectionIndex);
    ++LastRaidConnectionLoss;

    if (AvailableConnectionUpgrades.Num >= 1)
    {
        bool working = false;
        if (RespectWorkingHours == true)
        {
            double time = Unknown_141e3e440(startTime, 1.0f);
            if (time >= workStartDayFraction && time <= workEndDayFraction)
                working = true;
        }
        for (auto& upgrade : AvailableConnectionUpgrades)
        {
            if (!upgrade.Enabled)
                continue;
            bool inUse = false;
            if (upgrade.CanUpgradeBeUsedParallel == true)
            {
                if (Contains(*(const FIntSet*)upgrade.WorkingInConnections_raw, connectionIndex))
                    inUse = true;
            }
            else if (upgrade.UsingConnectionIndex == connectionIndex)
                inUse = true;
            if (!inUse)
                continue;

            if (!upgrade.CanUpgradeBeUsedParallel)
            {
                if (working == true && upgrade.AdditionalWorkersCount > 0)
                    LoseUpgrade(this, upgrade, gameTime, 5, connectionIndex);
                else if (!working && upgrade.AdditionalWorkersCount == 0)
                    LoseUpgrade(this, upgrade, gameTime, 6, connectionIndex);
            }
            Disconnect(upgrade, connectionIndex);
        }
    }
    sub_1404ac320(this, connectionIndex);
    int32 chain = EntConnections.Data[connectionIndex].RaidChainIndex;
    if (EntConnections.Data[connectionIndex].Done == true && chain >= 1)
    {
        if (!AlreadyRaided(RaidedEntrances, a))
            StartDEARaid(a, chain, gameTime);
        if (!AlreadyRaided(RaidedEntrances, b))
            StartDEARaid(b, chain, gameTime);
    }
    if (nameB.Text.Data)
        FMemoryFree(nameB.Text.Data);
    if (nameA.Text.Data)
        FMemoryFree(nameA.Text.Data);
}
