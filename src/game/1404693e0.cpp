// address: 0x1404693e0
// name: ATS_Manager::AfterRaidRelease
// uses: TArrayIntResizeTo = 0x14027eef0
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: TArrayRaidLogResizeGrow = 0x14048ba90
// uses: ATS_Manager::OnAfterRaidRelease = 0x1404ac980
#include "types/ATS_Manager.h"

void TArrayIntResizeTo(TArray<int32>* arr, int32 newMax);
void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum);

static inline void EmptyIntArray(TArray<int32>* arr)
{
    arr->Num = 0;
    if (arr->Max != 0)
    {
        TArrayIntResizeTo(arr, 0);
    }
}

static inline void AddRaidLog(TArray<FTS_RaidLog>* arr, const FTS_RaidLog& entry)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayRaidLogResizeGrow(arr, index);
    }
    arr->Data[index] = entry;
}

void ATS_Manager::AfterRaidRelease()
{
    LastRaidEntrancesLoss = RaidedEntrances.Num;
    HasCooldownLock = false;
    RaidReported = false;
    TunnelsBeeingRaided = false;
    LastEndRaidTime = 0.0f;
    EmptyIntArray(&RaidedEntrances);
    if (EntConnections.Num >= 1)
    {
        for (FTS_ConnectionData& conn : EntConnections)
        {
            if (conn.BeeingRaided == true)
            {
                conn.RaidedCount++;
                conn.RaidedDistance = 0.0f;
                conn.RaidedPerc = 0.0f;
                conn.RaidTime = 0.0f;
                conn.DoubleRaidTime = 0.0f;
                conn.DoubleRaidProgress = 0.0f;
                conn.EndRaidTime = 0.0f;
                conn.RaidChainIndex = 0;
            }
        }
    }
    FTS_RaidLog entry;
    entry.Timestamp = GetCurrentGameTime();
    entry.TypeIndex = 10;
    entry.IndexA = LastRaidConnectionLoss;
    entry.IndexB = LastRaidEntrancesLoss;
    entry.adtValue = (float)LastRaidUpgradeLoss;
    AddRaidLog(&RaidLog, entry);
    OnAfterRaidRelease(LastRaidConnectionLoss, LastRaidEntrancesLoss, LastRaidUpgradeLoss);
}
