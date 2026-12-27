// address: 0x14047b480
// name: UDayConditionsLoggerComponent::Init
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UDayConditionsLoggerComponent.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);

static inline void AddFloat(TArray<float>* arr, float value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayFloatResizeGrow(arr, index);
    }
    arr->Data[index] = value;
}

void UDayConditionsLoggerComponent::Init()
{
    for (int32 i = 0; i < 24; i++)
    {
        AddFloat(&Values, 0.0f);
        AddFloat(&Values, 0.0f);
        AddFloat(&Values, 0.0f);
    }
}
