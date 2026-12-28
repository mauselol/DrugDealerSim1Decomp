// address: 0x140477cf0
// name: UAbsorbedSubstance::GetDecompositedAmunt
// attempt: 106 of 357 bytes right, 58 of 85 instructions match
// uses: UAbsorbedSubstance::GetAbsorbedAmunt = 0x140475370
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

// Both callers already checked the upper bound.
static __forceinline float FractionBeforeEnd(float from, float to, float value)
{
    if (from > to) return 1.0f - InverseLerp(to, from, value, false);
    if (value <= from) return 0.0f;
    return (value - from) / (to - from);
}

float UAbsorbedSubstance::GetDecompositedAmunt(float time)
{
    float start = takenTime;
    float absorption = calcRateAbsorption / 24.0f;
    float absorbedAt = start + absorption;
    float end = calcRateDecomposition / 24.0f + absorption + start;
    if (time < start) return 0.0f;
    if (time >= end) return calcPower;

    float absorbed = GetAbsorbedAmunt(time - absorption);
    if (time < absorbedAt)
        return Lerp(0.0f, absorbed, FractionBeforeEnd(start, absorbedAt, time));
    return Lerp(absorbed, calcPower, FractionBeforeEnd(absorbedAt, end, time));
}
