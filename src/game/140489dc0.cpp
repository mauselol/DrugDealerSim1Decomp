// address: 0x140489dc0
// name: UWTACFactorsComponent::Reinitialize
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UWTACFactorsComponent.h"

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

void UWTACFactorsComponent::Reinitialize()
{
    for (int32 i = factorFloats.Num; i < targetFloatsCount; i++)
    {
        AddFloat(&factorFloats, 0.0f);
    }
}
