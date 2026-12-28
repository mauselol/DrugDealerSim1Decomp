// address: 0x14048b050
// name: UAddictionComp::ResetData
// uses: TArrayAddictionMarkResizeTo = 0x14048bce0
#include "types/UAddictionComp.h"

void TArrayAddictionMarkResizeTo(TArray<FAddictionMark>* arr, int32 newMax);

static inline void EmptyAddictionData(TArray<FAddictionMark>* arr)
{
    arr->Num = 0;
    if (arr->Max != 0)
    {
        TArrayAddictionMarkResizeTo(arr, 0);
    }
}

void UAddictionComp::ResetData()
{
    EmptyAddictionData(&AddictionData);
}
