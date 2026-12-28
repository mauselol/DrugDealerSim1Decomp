// address: 0x140490fb0
// name: UEB_BrainFunctions::StoreSelfData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_BrainFunctions.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);

void UEB_BrainFunctions::StoreSelfData(TArray<float>& data, int32 index)
{
    int32 num = data.Num;
    int32 needed = saveInnerPropertiesCount + index;
    if (num < needed)
    {
        for (int32 i = num; i < needed; ++i)
        {
            int32 slot = data.Num++;
            if (data.Num > data.Max)
                TArrayFloatResizeGrow(&data, slot);
            data.Data[slot] = 0.0f;
        }
    }
    data.Data[index] = Mathematics;
    data.Data[index + 1] = Navigation;
    data.Data[index + 2] = Observation;
    data.Data[index + 3] = Communication;
}
