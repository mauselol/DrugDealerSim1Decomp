// address: 0x1404774f0
// name: AWorldTimeAndConditions::GetCurrentMoonShadows
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: EvalTimeCurve = 0x140498f30
#include "types/AWorldTimeAndConditions.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);

bool AWorldTimeAndConditions::GetCurrentMoonShadows()
{
    float moonTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5);
    if (moonTime > 400.0f)
        return moonTime >= 2000.0f;
    return true;
}
