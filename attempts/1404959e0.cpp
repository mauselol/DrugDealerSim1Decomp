// address: 0x1404959e0
// name: UShiroBlueprint::calculateSky
// attempt: 164 of 937 bytes right, 88 of 206 instructions match
// uses: Unknown_1404990e0 = 0x1404990e0
// uses: FrictionCurve = 0x140495d90
// uses: Lerp = 0x140495e80
// uses: EvalTimeCurve = 0x140498f30
#include "types/UShiroBlueprint.h"

long long* Unknown_1404990e0(long long* result);
float FrictionCurve(float factor, int32 order);
float Lerp(float from, float to, float amount);
float EvalTimeCurve(float input, float startValue, float endValue, const float* times, const float* values, int32 count);

struct Unknown_Timer
{
    long long start;
    float* out;
};

static inline float BlendValues(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

static inline float Fraction(int32 from, int32 to, int32 value)
{
    if (value <= from) return 0.0f;
    if (value >= to) return 1.0f;
    return (value - from) * (1.0f / (to - from));
}

static inline float SeasonFraction(int32 value)
{
    float result = 0.0f;
    if (value > 22) result = Fraction(22, 44, value);
    else if (value < 22) result = Fraction(0, 22, value);
    else if (value == 22) result = 1.0f;
    return result;
}

void UShiroBlueprint::calculateSky(int32 day, int32 hour, int32 minute, bool& outIsDay, float& outSunAngle,
                                   float& outTwilight, float& outIntensity, bool& outFlag, float& outMicroseconds)
{
    outFlag = false;
    Unknown_Timer timer;
    timer.out = &outMicroseconds;
    Unknown_1404990e0(&timer.start);

    float season = FrictionCurve(SeasonFraction(day % 44), 3);
    float inverse = 1.0f - season;
    float sunrise = BlendValues(5.2f, 7.5f, season);
    float sunset = BlendValues(22.5f, 20.5f, season);
    float peak = BlendValues(1.9f, 1.65f, season);
    outTwilight = BlendValues(-10.0f, 10.0f, inverse);

    float time = minute / 60.0f;
    time += hour;
    float margin = (sunset - sunrise) * 0.15f;
    float dawn = sunrise - margin;
    dawn = dawn > 0.0f ? dawn : 0.0f;
    float dusk = sunset + margin;
    dusk = dusk < 24.0f ? dusk : 24.0f;

    float sunriseEnd = sunrise + margin;
    float sunsetStart = sunset - margin;

    float angle;
    if (time >= dawn && time <= dusk)
    {
        outIsDay = true;
        float times[] = { dawn, sunrise, sunriseEnd, sunsetStart, sunset, dusk };
        float values[] = { 0.0f, 0.4f, peak, peak, 0.4f, 0.0f };
        outIntensity = EvalTimeCurve(time, 0.0f, 0.0f, times, values, 6);
        float angleTimes[] = { dawn, sunrise, sunset, dusk };
        float angleValues[] = { -20.0f, 0.0f, 180.0f, 200.0f };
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
    *timer.out = (float)(int32)((end - timer.start) / 1000);
}
