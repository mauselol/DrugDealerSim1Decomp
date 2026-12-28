// address: 0x140478420
// name: UAbsorbedSubstanceComp::GetExcretedAmount
// attempt: 24 of 264 bytes right, 22 of 54 instructions match
// uses: UAbsorbedSubstanceComp::GetDecompositedAmount = 0x140477bf0
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstanceComp.h"

float InverseLerp(float from, float to, float value, bool unbound);

float UAbsorbedSubstanceComp::GetExcretedAmount(float time)
{
    float mass = takenMass;
    float duration = (calcRateAbsorption + calcRateDecomposition + calcRateExcretion) / 24.0f;
    float start = takenTime;
    float end = duration + start;
    if (!(time >= start))
        return 0.0f;
    if (time >= end)
        return mass;

    float decomposedFraction = GetDecompositedAmount(time) / mass;
    float progress;
    if (start > end)
        progress = 1.0f - InverseLerp(end, start, time, false);
    else if (!(time > start))
        progress = 0.0f;
    else
        progress = (time - start) / duration;
    return mass * progress * decomposedFraction;
}
