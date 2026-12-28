// address: 0x140490ec0
// name: UEB_BodyHealth::Unknown_140490ec0
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_BodyHealth.h"

void TArrayFloatResizeGrow(void* arr, int32 prevNum);

void UEB_BodyHealth::Unknown_140490ec0(TArray<float>* data, int32 start)
{
    int32 num = data->Num;
    int32 needed = saveInnerPropertiesCount + start;
    if (num < needed)
    {
    for (int32 i = num; i < needed; ++i)
    {
        int32 index = data->Num++;
        if (data->Num > data->Max)
            TArrayFloatResizeGrow(data, index);
        data->Data[index] = 0.0f;
    }
    }
    const float* source = &nervousSystem;
    for (int32 i = 0; i < 8; ++i)
        data->Data[start + i] = source[i];
}
