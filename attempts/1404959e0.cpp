// address: 0x1404959e0
// name: UShiroBlueprint::calculateSky
// attempt: 428 of 937 bytes right, 119 of 206 instructions match
// uses: Unknown_1404990e0 = 0x1404990e0
// uses: FrictionCurve = 0x140495d90
// uses: Lerp = 0x140495e80
// uses: EvalTimeCurve = 0x140498f30
#include "types/UShiroBlueprint.h"

long long* Unknown_1404990e0(long long* result);
float FrictionCurve(float factor, int32 order);
float Lerp(float from, float to, float amount);
float EvalTimeCurve(float input, float startValue, float endValue, const float* times, const float* values, int32 count);

static inline float SeasonFraction(int32 value)
{
    if (value == 22) return 1.0f;
    if (value < 22)
    {
        if (value > 0) return value * (1.0f / 22.0f);
        return 0.0f;
    }
    if (value > 22)
    {
        if (value < 44) return (value - 22) * (1.0f / 22.0f);
        return 1.0f;
    }
    return 0.0f;
}

void UShiroBlueprint::calculateSky(int32 day, int32 hour, int32 minute, bool& outIsDay, float& outSunAngle,
float& outTwilight, float& outIntensity, bool& outFlag, float& outMicroseconds)
{
    long long start;
    float* outMicrosecondsPtr = &outMicroseconds;
    outFlag = false;
    Unknown_1404990e0(&start);

    float season = FrictionCurve(SeasonFraction(day % 44), 3);
    float inverse = 1.0f - season;

    float sunrise;
    float sunset;
    float peak;
    if (season <= 0.0f)
    {
        sunrise = 5.2f;
        sunset = 22.5f;
        peak = 1.9f;
    }
    else if (season < 1.0f)
    {
        sunrise = season * 2.3f + 5.2f;
        sunset = Lerp(20.5f, 22.5f, inverse);
        peak = Lerp(1.65f, 1.9f, inverse);
    }
    else
    {
        sunrise = 7.5f;
        sunset = 20.5f;
        peak = 1.65f;
    }

    float time = minute / 60.0f + hour;
    float margin = (sunset - sunrise) * 0.15f;
    float dawn = sunrise - margin;
    float dusk = sunset + margin;
    dusk = dusk < 24.0f ? dusk : 24.0f;
    dawn = dawn > 0.0f ? dawn : 0.0f;

    if (inverse <= 0.0f)
        outTwilight = -10.0f;
    else if (inverse < 1.0f)
        outTwilight = inverse * 20.0f - 10.0f;
    else
        outTwilight = 10.0f;

    float angle;
    if (time >= dawn && time <= dusk)
    {
        float times[] = { dawn, sunrise, sunrise + margin, sunset - margin, sunset, dusk };
        float values[] = { 0.0f, 0.4f, peak, peak, 0.4f, 0.4f };
        float angleTimes[] = { dawn, sunrise, sunset, dusk };
        float angleValues[] = { 200.0f, 180.0f, 0.0f, -20.0f };
        outIsDay = true;
        outIntensity = EvalTimeCurve(time, 0.0f, dawn, times, values, 6);
        angle = EvalTimeCurve(time, -20.0f, 200.0f, angleTimes, angleValues, 4);
    }
    else
    {
        outIsDay = false;
        outIntensity = 0.0f;
        angle = time < dawn ? -20.0f : 200.0f;
    }
    outSunAngle = angle - 90.0f;

    long long end;
    Unknown_1404990e0(&end);
    *outMicrosecondsPtr = (float)(int32)((end - start) / 1000);
}
