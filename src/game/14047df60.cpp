// address: 0x14047df60
// name: UAddictionComp::LoadSaveData
// uses: TArrayAddictionMarkResizeGrow = 0x14048b720
// uses: FMemoryFree = 0x1404ec100
#include "types/UAddictionComp.h"

void TArrayAddictionMarkResizeGrow(TArray<FAddictionMark>* arr, int32 prevNum);
void FMemoryFree(void* ptr);

static inline void AddMark(TArray<FAddictionMark>* arr, const FAddictionMark& entry)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayAddictionMarkResizeGrow(arr, index);
    }
    arr->Data[index] = entry;
}

void UAddictionComp::LoadSaveData(TArray<float>& saveData)
{
    if (saveData.Num >= 2 && saveData.Data[0] == 1.0f)
    {
        int32 count = (int32)saveData.Data[1];
        if (count > 0)
        {
            if (saveData.Num >= count * saveDataStride + saveDataStart)
            {
                for (int32 i = 0; i < count; i++)
                {
                    int32 pos = i * saveDataStride + saveDataStart;
                    FAddictionMark mark;
                    mark.substanceIndex = (int32)saveData.Data[pos];
                    mark.startTime = saveData.Data[pos + 1];
                    mark.value = saveData.Data[pos + 2];
                    mark.endTime = saveData.Data[pos + 3];
                    mark.sustainTime = saveData.Data[pos + 4];
                    mark.decayTime = saveData.Data[pos + 5];
                    mark.unknown_18 = 0;
                    AddMark(&AddictionData, mark);
                }
            }
        }
    }
    if (saveData.Data)
        FMemoryFree(saveData.Data);
}
