// address: 0x1404689c0
// name: UAddictionComp::AddData
// uses: TArrayAddictionMarkResizeGrow = 0x14048b720
#include "types/UAddictionComp.h"

void TArrayAddictionMarkResizeGrow(TArray<FAddictionMark>* arr, int32 prevNum);

static inline void AddMark(TArray<FAddictionMark>* arr, const FAddictionMark& entry)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayAddictionMarkResizeGrow(arr, index);
    }
    arr->Data[index] = entry;
}

void UAddictionComp::AddData(int32 index, float startTime, float unused, float decayTime, float sustainTime)
{
    FAddictionMark mark;
    mark.substanceIndex = index;
    mark.startTime = startTime;
    mark.value = 0.0f;
    mark.endTime = startTime + sustainTime + decayTime;
    mark.sustainTime = sustainTime;
    mark.decayTime = decayTime;
    mark.unknown_18 = 0;
    AddMark(&AddictionData, mark);
}
