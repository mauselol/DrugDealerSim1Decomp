// address: 0x140485c80
// name: AWorldTimeAndConditions::ReInitLoggers
// uses: FMemoryFree = 0x1404ec100
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: UDayConditionsLogger_UE::ClassInit = 0x140470ac0
#include "types/AWorldTimeAndConditions.h"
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

static inline void InitCloudLogger(UDayConditionsLogger_UE* logger)
{
    EmptyFloatArray(&logger->calcProgresses);
    EmptyFloatArray(&logger->vals);
    logger->commitingMode = false;
    logger->lastWriteIndex = -1;
    logger->firstCommitIndex = -1;
    logger->startCommitVal = -1.0f;
    logger->endCommitVal = -1.0f;
    logger->curWriteIndex = 0;
    logger->tempDebProgress = 0.0f;
    for (int32 h = 0; h < logger->hoursCount; h++)
    {
        for (int32 m = 0; m < logger->markupsPerHour; m++)
        {
            AddFloat(&logger->vals, 0.0f);
            AddFloat(&logger->calcProgresses, -1.0f);
        }
    }
}

void AWorldTimeAndConditions::ReInitLoggers()
{
    TArray<UDayConditionsLogger_UE*>& rainLoggers = seasonRainDetails;
    TArray<UDayConditionsLogger_UE*>& fogLoggers = seasonHeatProfile;
    for (int32 i = 0; i < yearDaysLen; i++)
    {
        InitCloudLogger(seasonClouds.Data[i]);
        seasonFogLevels.Data[i]->ClassInit();
        rainLoggers.Data[i]->ClassInit();
        fogLoggers.Data[i]->ClassInit();
    }
}
