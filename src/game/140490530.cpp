// address: 0x140490530
// name: UAddictionComp::StoreSaveData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UAddictionComp.h"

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

void UAddictionComp::StoreSaveData(TArray<float>* saveData)
{
    int32 markIndex = 0;
    int32 saveNum = saveData->Num;
    int32 needed = saveDataStride * AddictionData.Num + saveDataStart;
    if (saveNum < needed)
    {
        uint64 addCount = (uint32)needed - (uint32)saveNum;
        do
        {
            AddFloat(saveData, 0.0f);
            addCount--;
        } while (addCount != 0);
    }

    saveData->Data[0] = 1.0f;
    saveData->Data[saveDataStart - 1] = (float)AddictionData.Num;

    for (const FAddictionMark& mark : AddictionData)
    {
        int32 base = markIndex * saveDataStride + saveDataStart;
        saveData->Data[base] = (float)mark.substanceIndex;
        saveData->Data[base + 1] = mark.startTime;
        saveData->Data[base + 2] = mark.value;
        saveData->Data[base + 3] = mark.endTime;
        saveData->Data[base + 4] = mark.sustainTime;
        saveData->Data[base + 5] = mark.decayTime;
        markIndex++;
    }
}
