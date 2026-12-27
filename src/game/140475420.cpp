// address: 0x140475420
// name: UAbsorbedSubstanceComp::GetAbsorbedAmunt
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UAbsorbedSubstanceComp.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

static inline float InverseLerpClamped(float from, float to, float value, float span)
{
    if (from > to)
    {
        return 1.0f - InverseLerp(to, from, value, false);
    }
    if (!(value > from))
    {
        return 0.0f;
    }
    return (value - from) / span;
}

float UAbsorbedSubstanceComp::GetAbsorbedAmunt(float time)
{
    float absorptionDuration = calcRateAbsorption * (1.0f / 24.0f);
    float endTime = takenTime + absorptionDuration;
    if (!(endTime > time))
    {
        return takenMass;
    }
    if (time < takenTime)
    {
        return 0.0f;
    }
    return Lerp(0.0f, takenMass, InverseLerpClamped(takenTime, endTime, time, absorptionDuration));
}
