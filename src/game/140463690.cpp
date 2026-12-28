// address: 0x140463690
// name: CopyConnectionData
// uses: TArray8ResizeTo = 0x1403092a0
// uses: FMemoryMove = 0x141e3e34a
#include "types/FTS_ConnectionData.h"

void TArray8ResizeTo(void* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const wchar_t* src, uint64 size);

template <class T>
static inline void CopyArray(TArray<T>* dst, const TArray<T>* src)
{
    dst->Data = 0;
    int32 num = src->Num;
    T* srcData = src->Data;
    dst->Num = num;
    if (num == 0)
    {
        dst->Max = 0;
        return;
    }
    TArray8ResizeTo(dst, num, 0);
    FMemoryMove(dst->Data, (const wchar_t*)srcData, (uint64)num * 8);
}

FTS_ConnectionData* CopyConnectionData(FTS_ConnectionData* dst, const FTS_ConnectionData* src)
{
    dst->ConnectionIndex = src->ConnectionIndex;
    dst->EntIndexA = src->EntIndexA;
    dst->EntIndexB = src->EntIndexB;
    dst->TotalDistance = src->TotalDistance;
    dst->DugDistance = src->DugDistance;
    dst->MoneyForDig = src->MoneyForDig;
    dst->MoneySpend = src->MoneySpend;
    dst->CurrentDigSpeedPerHour = src->CurrentDigSpeedPerHour;
    dst->CurrentHourCost = src->CurrentHourCost;
    dst->CurrentMeterCost = src->CurrentMeterCost;
    dst->CurrentWorkersWalkSpeed = src->CurrentWorkersWalkSpeed;
    dst->CurrentWorkDigTime = src->CurrentWorkDigTime;
    dst->CurrentDEASeekSpeedFactor = src->CurrentDEASeekSpeedFactor;
    dst->CurrentWorkersEffieciency = src->CurrentWorkersEffieciency;
    dst->BaseWorkersCount = src->BaseWorkersCount;
    dst->CreationTime = src->CreationTime;
    CopyArray(&dst->PayLog, &src->PayLog);
    CopyArray(&dst->UpgradesLog, &src->UpgradesLog);
    dst->Done = src->Done;
    dst->RaidedCount = src->RaidedCount;
    dst->LastReportedProgress = src->LastReportedProgress;
    dst->NextProgressReport = src->NextProgressReport;
    dst->LastReportedRaidProgress = src->LastReportedRaidProgress;
    dst->NextRaidProgressReport = src->NextRaidProgressReport;
    dst->BeeingRaided = src->BeeingRaided;
    dst->RaidedDistance = src->RaidedDistance;
    dst->RaidedPerc = src->RaidedPerc;
    dst->RaidedEntranceA = src->RaidedEntranceA;
    dst->RaidedEntranceB = src->RaidedEntranceB;
    dst->RaidTime = src->RaidTime;
    dst->DoubleRaidTime = src->DoubleRaidTime;
    dst->DoubleRaidProgress = src->DoubleRaidProgress;
    dst->EndRaidTime = src->EndRaidTime;
    dst->RaidChainIndex = src->RaidChainIndex;
    dst->OldConnectionIndex = src->OldConnectionIndex;
    dst->RaidLeftTime = src->RaidLeftTime;
    return dst;
}
