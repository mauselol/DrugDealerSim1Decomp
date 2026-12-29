// address: 0x140477cf0
// name: UAbsorbedSubstance::GetDecompositedAmunt
// uses: UAbsorbedSubstance::GetAbsorbedAmunt = 0x140475370
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

static __forceinline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

float UAbsorbedSubstance::GetDecompositedAmunt(float time)
{
    float decomposition = calcRateDecomposition * (1.0f / 24.0f);
    float absorption = calcRateAbsorption * (1.0f / 24.0f);
    float start = takenTime;
    float absorbedAt = absorption;
    float end = absorbedAt + decomposition;
    absorbedAt += start;
    end += start;
    if (!(time >= start))
        return 0.0f;
    if (time >= end)
        return calcPower;

    float absorbed = GetAbsorbedAmunt(time - absorption);
    if (time < absorbedAt)
        return Lerp(0.0f, absorbed, InverseLerpClamped(start, absorbedAt, time));
    return Lerp(absorbed, calcPower, InverseLerpClamped(absorbedAt, end, time));
}
