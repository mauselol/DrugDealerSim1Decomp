// address: 0x140498f30
// name: EvalTimeCurve
// uses: FrictionCurve = 0x140495d90
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "core.h"

float FrictionCurve(float factor, int32 order);
float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool unbound);

static inline float TimeFraction(float from, float to, float input)
{
    if (from > to) return 1.0f - InverseLerp(to, from, input, false);
    if (input <= from) return 0.0f;
    if (input >= to) return 1.0f;
    return (input - from) / (to - from);
}

static inline float BlendValues(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

float EvalTimeCurve(float input, float startValue, float endValue, const float* times, const float* values, int32 count)
{
    int32 next = -1;
    for (int32 i = 0; i < count; ++i)
    {
        float time = times[i];
        if (input < time)
        {
            next = i;
            break;
        }
        if (input == time) return values[i];
    }

    float from, to, start, end;
    if (next < 0)
    {
        if (values[count - 1] == endValue) return endValue;
        start = times[count - 1];
        end = 24.0f;
        from = values[count - 1];
        to = endValue;
    }
    else if (next == 0)
    {
        if (values[0] == startValue) return startValue;
        start = 0.0f;
        end = times[0];
        from = startValue;
        to = values[0];
    }
    else
    {
        start = times[next - 1];
        from = values[next - 1];
        end = times[next];
        to = values[next];
    }
    if (from == to) return from;
    return BlendValues(from, to, FrictionCurve(TimeFraction(start, end, input), 3));
}
