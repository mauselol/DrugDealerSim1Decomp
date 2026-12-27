// address: 0x140475370
// name: UAbsorbedSubstance::GetAbsorbedAmunt
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UAbsorbedSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
    {
        return 1.0f - InverseLerp(to, from, value, false);
    }
    if (!(value > from))
    {
        return 0.0f;
    }
    return 1.0f;
}

float UAbsorbedSubstance::GetAbsorbedAmunt(float time)
{
    float endTime = takenTime + calcRateAbsorption * (1.0f / 24.0f);
    if (!(endTime > time))
    {
        return calcPower;
    }
    if (time < takenTime)
    {
        return 0.0f;
    }
    // Original game passes endTime instead of time as value here.
    float alpha = InverseLerpClamped(takenTime, endTime, endTime);
    return Lerp(0.0f, calcPower, alpha);
}
