// address: 0x1404776d0
// name: AWorldTimeAndConditions::GetCurrentShadowSettings
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: EvalTimeCurve = 0x140498f30
#include "types/AWorldTimeAndConditions.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);

void AWorldTimeAndConditions::GetCurrentShadowSettings(bool& sunShadows, bool& moonShadows)
{
    float sunTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5);
    sunShadows = sunTime >= sunrise_UltraSkyTime && !(sunTime > sunset_UltraSkyTime);
    float moonTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5);
    moonShadows = !(moonTime > 400.0f) || moonTime >= 2000.0f;
    moonReportedShadows = moonShadows;
    sunReportedShadows = sunShadows;
}
