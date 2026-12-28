// address: 0x140477850
// name: AWorldTimeAndConditions::GetCurrentTimeForUltraSky
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: EvalTimeCurve = 0x140498f30
#include "types/AWorldTimeAndConditions.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);

float AWorldTimeAndConditions::GetCurrentTimeForUltraSky()
{
    return EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5);
}
