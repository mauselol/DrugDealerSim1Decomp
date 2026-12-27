// address: 0x1404777f0
// name: AWorldTimeAndConditions::GetCurrentSunShadows
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: EvalTimeCurve = 0x140498f30
#include "types/AWorldTimeAndConditions.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);

bool AWorldTimeAndConditions::GetCurrentSunShadows()
{
    float sunTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5);
    if (sunTime >= sunrise_UltraSkyTime)
        return !(sunTime > sunset_UltraSkyTime);
    return false;
}
