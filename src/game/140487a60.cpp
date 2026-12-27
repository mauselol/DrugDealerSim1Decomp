// address: 0x140487a60
// name: ATS_Manager::RecalcProgressReports
// uses: TArrayIntResizeTo = 0x14027eef0
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/ATS_Manager.h"
#include <intrin.h>

void TArrayIntResizeTo(void* arr, int32 newMax);
void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);

static inline void EmptyFloatArray(TArray<float>* arr)
{
    arr->Num = 0;
    if (arr->Max != 0)
        TArrayIntResizeTo(arr, 0);
}

static inline void AddFloat(TArray<float>* arr, float value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        TArrayFloatResizeGrow(arr, index);
    arr->Data[index] = value;
}

static inline int32 RoundDownToInt(float value)
{
    return _mm_cvtss_si32(_mm_set_ss(value + value - 0.5f)) >> 1;
}

void ATS_Manager::RecalcProgressReports()
{
    int32 dugCount = RoundDownToInt((DugReportStepProgress + 1.0f) / DugReportStepProgress);
    int32 raidCount = RoundDownToInt((DEARaidReportStepProgress + 1.0f) / DEARaidReportStepProgress);
    EmptyFloatArray(&dugReportSteps);
    EmptyFloatArray(&raidReportSteps);

    float dugAccum = DugReportStepProgress;
    float raidAccum = DEARaidReportStepProgress;
    for (int32 i = 0; i <= dugCount; ++i)
    {
        AddFloat(&dugReportSteps, dugAccum);
        dugAccum += DugReportStepProgress;
    }

    for (int32 i = 0; i <= raidCount; ++i)
    {
        AddFloat(&raidReportSteps, raidAccum);
        raidAccum += DEARaidReportStepProgress;
    }

    if (EntConnections.Num >= 1)
    {
        for (FTS_ConnectionData& conn : EntConnections)
        {
            for (int32 i = 0; i <= dugCount; ++i)
            {
                float step = dugReportSteps.Data[i];
                if (!(conn.LastReportedProgress >= step))
                {
                    conn.NextProgressReport = step;
                    break;
                }
            }
            for (int32 i = 0; i <= raidCount; ++i)
            {
                float step = raidReportSteps.Data[i];
                if (!(conn.LastReportedRaidProgress >= step))
                {
                    conn.NextRaidProgressReport = step;
                    break;
                }
            }
        }
    }
}
