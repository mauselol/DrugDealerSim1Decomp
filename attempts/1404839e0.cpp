// address: 0x1404839e0
// name: ATS_Manager::PrepareDataForSave
// attempt: 457 of 1927 bytes right, 330 of 407 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: TArray8ResizeTo = 0x1403092a0
// uses: FMemoryMove = 0x141e3e34a
// uses: FMemoryFree = 0x1404ec100
// uses: FreeUpgradeIndex = 0x14043dea0
#include "types/ATS_Manager.h"

void TArrayFloatResizeGrow(void* arr, int32 prevNum);
void TArray8ResizeTo(void* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);
void FMemoryFree(void* ptr);
void FreeUpgradeIndex(void* map);

template <class T>
static inline void CopyArray8(TArray<T>& dst, const TArray<T>& src)
{
    dst.Data = nullptr;
    int32 num = src.Num;
    T* srcData = src.Data;
    dst.Num = num;
    if (!num)
    {
        dst.Max = 0;
        return;
    }
    TArray8ResizeTo(&dst, num, 0);
    FMemoryMove(dst.Data, srcData, (uint64)num * sizeof(T));
}

static inline void FreeArrayData(void* data)
{
    if (data)
        FMemoryFree(data);
}

static inline void AddFloat(TArray<float>& arr, float value)
{
    int32 index = arr.Num;
    arr.Num = index + 1;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(&arr, index);
    arr.Data[index] = value;
}

struct FLocalIntMapBits
{
    uint32 Words[4];
};

struct FLocalIntMap
{
    void* Data;
    int32 Num;
    int32 Max;
    FLocalIntMapBits InlineBits;
    uint32* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    void* InlineHash;
    void* Hash;
    int32 HashSize;
    int32 Unknown4C;
};

static inline void InitIntMap(FLocalIntMap& m)
{
    m.InlineHash = nullptr;
    m.Unknown4C = 0;
    m.Data = nullptr;
    m.Num = 0;
    m.Max = 0;
    m.SecondaryBits = nullptr;
    m.NumBits = 0;
    m.MaxBits = 0;
    m.FirstFreeIndex = -1;
    m.NumFreeIndices = 0;
    m.Hash = nullptr;
}

static inline void DestroyIntMap(FLocalIntMap& m)
{
    m.HashSize = 0;
    FreeUpgradeIndex(&m);
}


void ATS_Manager::PrepareDataForSave()
{
    if (SaveSpace0.Num >= 1)
    {
        for (int32 i = 1; i < SaveSpace0.Num; ++i)
            SaveSpace0.Data[i] = 0.0f;
    }
    else
    {
        AddFloat(SaveSpace0, 1.0f);
    }

    int32 numConnections = EntConnections.Num;
    int32 numRaidLog = RaidLog.Num;
    int32 numRaidedEntrances = RaidedEntrances.Num;
    int32 requiredSize = 25 + numConnections * 50 + numRaidLog * 10 + numRaidedEntrances;

    if (SaveSpace0.Num < requiredSize)
    {
        for (int32 i = SaveSpace0.Num; i < requiredSize; ++i)
            AddFloat(SaveSpace0, 0.0f);
    }

    FLocalIntMap mapB;
    InitIntMap(mapB);
    FLocalIntMap mapA;
    InitIntMap(mapA);

    SaveSpace0.Data[1] = (float)raidDifficultyLevel;
    SaveSpace0.Data[2] = LastMoneyTake;
    SaveSpace0.Data[3] = LastDugDistance;
    SaveSpace0.Data[4] = LastMoneyAmount;
    SaveSpace0.Data[5] = LastEndRaidTime;
    SaveSpace0.Data[6] = (float)LastRaidConnectionLoss;
    SaveSpace0.Data[7] = (float)LastRaidEntrancesLoss;
    SaveSpace0.Data[8] = (float)LastRaidUpgradeLoss;
    SaveSpace0.Data[15] = (float)numConnections;
    SaveSpace0.Data[16] = (float)numRaidLog;
    mapB.InlineBits = FLocalIntMapBits{};
    mapA.InlineBits = FLocalIntMapBits{};
    SaveSpace0.Data[17] = (float)numRaidedEntrances;

    for (int32 i = 0; i < numConnections; ++i)
    {
        const FTS_ConnectionData& source = EntConnections.Data[i];
        FTS_ConnectionData conn;
        conn.ConnectionIndex = source.ConnectionIndex;
        conn.EntIndexA = source.EntIndexA;
        conn.EntIndexB = source.EntIndexB;
        conn.TotalDistance = source.TotalDistance;
        conn.DugDistance = source.DugDistance;
        conn.MoneyForDig = source.MoneyForDig;
        conn.MoneySpend = source.MoneySpend;
        conn.CurrentDigSpeedPerHour = source.CurrentDigSpeedPerHour;
        conn.CurrentHourCost = source.CurrentHourCost;
        conn.CurrentMeterCost = source.CurrentMeterCost;
        conn.CurrentWorkersWalkSpeed = source.CurrentWorkersWalkSpeed;
        conn.CurrentWorkDigTime = source.CurrentWorkDigTime;
        conn.CurrentDEASeekSpeedFactor = source.CurrentDEASeekSpeedFactor;
        conn.CurrentWorkersEffieciency = source.CurrentWorkersEffieciency;
        conn.BaseWorkersCount = source.BaseWorkersCount;
        conn.CreationTime = source.CreationTime;
        CopyArray8(conn.PayLog, source.PayLog);
        void* payData = conn.PayLog.Data;
        CopyArray8(conn.UpgradesLog, source.UpgradesLog);
        void* upgradesData = conn.UpgradesLog.Data;
        const bool done = source.Done;
        const int32 raidedCount = source.RaidedCount;
        const float lastReportedProgress = source.LastReportedProgress;
        const float lastReportedRaidProgress = source.LastReportedRaidProgress;
        const bool beeingRaided = source.BeeingRaided;
        const float raidedDistance = source.RaidedDistance;
        const float raidedPerc = source.RaidedPerc;
        const bool raidedEntranceA = source.RaidedEntranceA;
        const bool raidedEntranceB = source.RaidedEntranceB;
        const float raidTime = source.RaidTime;
        const float doubleRaidTime = source.DoubleRaidTime;
        const float doubleRaidProgress = source.DoubleRaidProgress;
        const float endRaidTime = source.EndRaidTime;
        const int32 raidChainIndex = source.RaidChainIndex;
        const int32 oldConnectionIndex = source.OldConnectionIndex;
        int32 base = 25 + conn.ConnectionIndex * 50;
        SaveSpace0.Data[base] = (float)conn.ConnectionIndex;
        SaveSpace0.Data[base + 1] = (float)conn.EntIndexA;
        SaveSpace0.Data[base + 2] = (float)conn.EntIndexB;
        SaveSpace0.Data[base + 3] = (float)conn.BaseWorkersCount;
        SaveSpace0.Data[base + 4] = conn.TotalDistance;
        SaveSpace0.Data[base + 5] = conn.DugDistance;
        SaveSpace0.Data[base + 6] = conn.MoneyForDig;
        SaveSpace0.Data[base + 7] = conn.MoneySpend;
        SaveSpace0.Data[base + 8] = conn.CurrentDigSpeedPerHour;
        SaveSpace0.Data[base + 9] = conn.CurrentHourCost;
        SaveSpace0.Data[base + 10] = conn.CurrentMeterCost;
        SaveSpace0.Data[base + 11] = conn.CurrentWorkersWalkSpeed;
        SaveSpace0.Data[base + 12] = conn.CurrentWorkDigTime;
        SaveSpace0.Data[base + 13] = conn.CurrentDEASeekSpeedFactor;
        SaveSpace0.Data[base + 14] = conn.CurrentWorkersEffieciency;
        SaveSpace0.Data[base + 15] = conn.CreationTime;
        if (done == true)
            SaveSpace0.Data[base + 16] = 1.0f;
        SaveSpace0.Data[base + 17] = (float)raidedCount;
        SaveSpace0.Data[base + 18] = lastReportedProgress;
        SaveSpace0.Data[base + 19] = lastReportedRaidProgress;
        if (beeingRaided == true)
            SaveSpace0.Data[base + 20] = 1.0f;
        SaveSpace0.Data[base + 21] = raidedDistance;
        SaveSpace0.Data[base + 22] = raidedPerc;
        if (raidedEntranceA == true)
            SaveSpace0.Data[base + 23] = 1.0f;
        if (raidedEntranceB == true)
            SaveSpace0.Data[base + 24] = 1.0f;
        SaveSpace0.Data[base + 25] = raidTime;
        SaveSpace0.Data[base + 26] = doubleRaidTime;
        SaveSpace0.Data[base + 27] = doubleRaidProgress;
        SaveSpace0.Data[base + 28] = endRaidTime;
        SaveSpace0.Data[base + 29] = (float)raidChainIndex;
        SaveSpace0.Data[base + 30] = (float)oldConnectionIndex;

        FreeArrayData(upgradesData);
        FreeArrayData(payData);
    }

    DestroyIntMap(mapA);
    DestroyIntMap(mapB);
}
