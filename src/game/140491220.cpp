// address: 0x140491220
// name: UEB_Physical::StoreSelfData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_Physical.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 oldNum);

static inline void AddFloat(TArray<float>& list, float value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

void UEB_Physical::StoreSelfData(TArray<float>& data, int32 startIndex)
{
    int32 num = data.Num;
    int32 needed = saveInnerPropertiesCount + startIndex;
    if (num < needed)
    {
        uint64 missing = (uint32)(needed - num);
        do
            AddFloat(data, 0.0f);
        while (--missing);
    }

    data.Data[startIndex] = MovementSpeed;
    data.Data[startIndex + 1] = staminaMultiplier;
    data.Data[startIndex + 2] = MovementCoordination;
    data.Data[startIndex + 3] = IrisDisfunction;
    data.Data[startIndex + 4] = Seizures;
}
