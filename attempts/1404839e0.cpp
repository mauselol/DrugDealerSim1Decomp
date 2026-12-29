// address: 0x1404839e0
// name: ATS_Manager::PrepareDataForSave
// attempt: 154 of 1927 bytes right, 237 of 407 instructions match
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
static inline TArray<T> CopyArray8(const TArray<T>& src)
{
    TArray<T> dst;
    dst.Data = nullptr;
    int32 num = src.Num;
    T* srcData = src.Data;
    dst.Num = num;
    if (!num)
    {
        dst.Max = 0;
        return dst;
    }
    TArray8ResizeTo(&dst, num, 0);
    FMemoryMove(dst.Data, srcData, (uint64)num * sizeof(T));
    return dst;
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

struct FLocalIntMap
{
    void* Data;
    int32 Num;
    int32 Max;
    uint32 InlineBits[4];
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
    m.Data = nullptr;
    m.Num = 0;
    m.Max = 0;
    m.InlineBits[0] = 0;
    m.InlineBits[1] = 0;
    m.InlineBits[2] = 0;
    m.InlineBits[3] = 0;
    m.SecondaryBits = nullptr;
    m.NumBits = 0;
    m.MaxBits = 0;
    m.FirstFreeIndex = -1;
    m.NumFreeIndices = 0;
    m.InlineHash = nullptr;
    m.Hash = nullptr;
    m.Unknown4C = 0;
}

static inline void DestroyIntMap(FLocalIntMap& m)
{
    m.HashSize = 0;
    FreeUpgradeIndex(&m);
}

static __forceinline void CopyConnection(FTS_ConnectionData& dst, const FTS_ConnectionData& src)
{
    dst.ConnectionIndex = src.ConnectionIndex;
    dst.EntIndexA = src.EntIndexA;
    dst.EntIndexB = src.EntIndexB;
    dst.TotalDistance = src.TotalDistance;
    dst.DugDistance = src.DugDistance;
    dst.MoneyForDig = src.MoneyForDig;
    dst.MoneySpend = src.MoneySpend;
    dst.CurrentDigSpeedPerHour = src.CurrentDigSpeedPerHour;
    dst.CurrentHourCost = src.CurrentHourCost;
    dst.CurrentMeterCost = src.CurrentMeterCost;
    dst.CurrentWorkersWalkSpeed = src.CurrentWorkersWalkSpeed;
    dst.CurrentWorkDigTime = src.CurrentWorkDigTime;
    dst.CurrentDEASeekSpeedFactor = src.CurrentDEASeekSpeedFactor;
    dst.CurrentWorkersEffieciency = src.CurrentWorkersEffieciency;
    dst.BaseWorkersCount = src.BaseWorkersCount;
    dst.CreationTime = src.CreationTime;
    dst.PayLog = CopyArray8(src.PayLog);
    dst.UpgradesLog = CopyArray8(src.UpgradesLog);
    dst.Done = src.Done;
    dst.RaidedCount = src.RaidedCount;
    dst.LastReportedProgress = src.LastReportedProgress;
    dst.NextProgressReport = src.NextProgressReport;
    dst.LastReportedRaidProgress = src.LastReportedRaidProgress;
    dst.NextRaidProgressReport = src.NextRaidProgressReport;
    dst.BeeingRaided = src.BeeingRaided;
    dst.RaidedDistance = src.RaidedDistance;
    dst.RaidedPerc = src.RaidedPerc;
    dst.RaidedEntranceA = src.RaidedEntranceA;
    dst.RaidedEntranceB = src.RaidedEntranceB;
    dst.RaidTime = src.RaidTime;
    dst.DoubleRaidTime = src.DoubleRaidTime;
    dst.DoubleRaidProgress = src.DoubleRaidProgress;
    dst.EndRaidTime = src.EndRaidTime;
    dst.RaidChainIndex = src.RaidChainIndex;
    dst.OldConnectionIndex = src.OldConnectionIndex;
    dst.RaidLeftTime = src.RaidLeftTime;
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

    FLocalIntMap mapA;
    InitIntMap(mapA);
    FLocalIntMap mapB;
    InitIntMap(mapB);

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
    SaveSpace0.Data[17] = (float)numRaidedEntrances;

    for (int32 i = 0; i < numConnections; ++i)
    {
        FTS_ConnectionData conn;
        CopyConnection(conn, EntConnections.Data[i]);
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
        if (conn.Done == true)
            SaveSpace0.Data[base + 16] = 1.0f;
        SaveSpace0.Data[base + 17] = (float)conn.RaidedCount;
        SaveSpace0.Data[base + 18] = conn.LastReportedProgress;
        SaveSpace0.Data[base + 19] = conn.LastReportedRaidProgress;
        if (conn.BeeingRaided == true)
            SaveSpace0.Data[base + 20] = 1.0f;
        SaveSpace0.Data[base + 21] = conn.RaidedDistance;
        SaveSpace0.Data[base + 22] = conn.RaidedPerc;
        if (conn.RaidedEntranceA == true)
            SaveSpace0.Data[base + 23] = 1.0f;
        if (conn.RaidedEntranceB == true)
            SaveSpace0.Data[base + 24] = 1.0f;
        SaveSpace0.Data[base + 25] = conn.RaidTime;
        SaveSpace0.Data[base + 26] = conn.DoubleRaidTime;
        SaveSpace0.Data[base + 27] = conn.DoubleRaidProgress;
        SaveSpace0.Data[base + 28] = conn.EndRaidTime;
        SaveSpace0.Data[base + 29] = (float)conn.RaidChainIndex;
        SaveSpace0.Data[base + 30] = (float)conn.OldConnectionIndex;

        FreeArrayData(conn.UpgradesLog.Data);
        FreeArrayData(conn.PayLog.Data);
    }

    DestroyIntMap(mapB);
    DestroyIntMap(mapA);
}
