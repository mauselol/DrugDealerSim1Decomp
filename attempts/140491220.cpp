// address: 0x140491220
// name: UEB_Physical::StoreSelfData
// attempt: 145 of 195 bytes right, 50 of 54 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_Physical.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);

static inline void Add(TArray<float>& arr, float value)
{
    const int32 index = arr.Num++;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(&arr, index);
    arr.Data[index] = value;
}

void UEB_Physical::StoreSelfData(TArray<float>& data, int32 startIndex)
{
    const int32 needed = saveInnerPropertiesCount + startIndex;
    for (int32 i = data.Num; i < needed; i++)
        Add(data, 0.0f);
    data.Data[startIndex] = MovementSpeed;
    data.Data[startIndex + 1] = staminaMultiplier;
    data.Data[startIndex + 2] = MovementCoordination;
    data.Data[startIndex + 3] = IrisDisfunction;
    data.Data[startIndex + 4] = Seizures;
}
