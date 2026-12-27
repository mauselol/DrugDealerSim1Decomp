// address: 0x14047e2d0
// name: ATS_Manager::LogRaidAction
// uses: TArrayRaidLogResizeGrow = 0x14048ba90
#include "types/ATS_Manager.h"

void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum);

static inline void AddRaidLog(TArray<FTS_RaidLog>* arr, const FTS_RaidLog& entry)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayRaidLogResizeGrow(arr, index);
    }
    arr->Data[index] = entry;
}

void ATS_Manager::LogRaidAction(float timestamp, int32 typeIndex, int32 indexA, int32 indexB, float adtValue)
{
    FTS_RaidLog entry;
    entry.Timestamp = timestamp;
    entry.TypeIndex = typeIndex;
    entry.IndexA = indexA;
    entry.IndexB = indexB;
    entry.adtValue = adtValue;
    AddRaidLog(&RaidLog, entry);
}
