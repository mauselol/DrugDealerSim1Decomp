// address: 0x140470ac0
// name: UDayConditionsLogger_UE::ClassInit
// uses: FMemoryFree = 0x1404ec100
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UDayConditionsLogger_UE.h"

void FMemoryFree(void* ptr);
void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);

static inline void EmptyFloatArray(TArray<float>* arr)
{
    TArray<float> empty = {};
    if (arr != &empty)
    {
        if (arr->Data)
        {
            FMemoryFree(arr->Data);
        }
        arr->Data = 0;
        arr->Num = 0;
        arr->Max = 0;
    }
}

static inline void AddFloat(TArray<float>* arr, float value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayFloatResizeGrow(arr, index);
    }
    arr->Data[index] = value;
}

void UDayConditionsLogger_UE::ClassInit()
{
    EmptyFloatArray(&calcProgresses);
    EmptyFloatArray(&vals);
    commitingMode = false;
    lastWriteIndex = -1;
    firstCommitIndex = -1;
    startCommitVal = -1.0f;
    endCommitVal = -1.0f;
    curWriteIndex = 0;
    tempDebProgress = 0.0f;
    for (int32 h = 0; h < hoursCount; h++)
    {
        for (int32 m = 0; m < markupsPerHour; m++)
        {
            AddFloat(&vals, 0.0f);
            AddFloat(&calcProgresses, -1.0f);
        }
    }
}
