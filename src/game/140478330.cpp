// address: 0x140478330
// name: UAbsorbedSubstance::GetExcretedAmount
// uses: UAbsorbedSubstance::GetDecompositedAmunt = 0x140477cf0
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

float UAbsorbedSubstance::GetExcretedAmount(float time)
{
    float decomposition = calcRateDecomposition * (1.0f / 24.0f);
    float absorption = calcRateAbsorption * (1.0f / 24.0f);
    float excretion = calcRateExcretion * (1.0f / 24.0f);
    float start = absorption + decomposition;
    float end = start + excretion;
    end += takenTime;
    start += takenTime;
    if (!(time >= start))
        return 0.0f;
    if (time >= end)
        return calcPower;

    float decomposed = GetDecompositedAmunt(time - decomposition);
    return Lerp(decomposed, calcPower, InverseLerpClamped(start, end, time));
}
