// address: 0x1404912f0
// name: UEB_Spirit::StoreSelfData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_Spirit.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 oldNum);

static inline void AddFloat(TArray<float>& list, float value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

void UEB_Spirit::StoreSelfData(TArray<float>& data, int32 offset)
{
    int32 num = data.Num;
    int32 needed = saveInnerPropertiesCount + offset;
    if (num < needed)
    {
        uint64 missing = (uint32)(needed - num);
        do
            AddFloat(data, 0.0f);
        while (--missing);
    }

    data.Data[offset] = Afraid;
    data.Data[offset + 1] = Agrresive;
    data.Data[offset + 2] = Sad;
    data.Data[offset + 3] = Happy;
    data.Data[offset + 4] = Calm;
    data.Data[offset + 5] = Enraged;
}
