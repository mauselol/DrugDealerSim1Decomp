// address: 0x140477bf0
// name: UAbsorbedSubstanceComp::GetDecompositedAmount
// attempt: 93 of 255 bytes right, 28 of 53 instructions match
// uses: UAbsorbedSubstanceComp::GetAbsorbedAmunt = 0x140475420
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstanceComp.h"

float InverseLerp(float from, float to, float value, bool unbound);

float UAbsorbedSubstanceComp::GetDecompositedAmount(float time)
{
    float start = takenTime;
    float duration = (calcRateDecomposition + calcRateAbsorption) * (1.0f / 24.0f);
    float endTime = start + duration;
    if (time < start)
        return 0.0f;
    if (time >= endTime)
        return takenMass;

    float mass = takenMass;
    float absorbedMass = GetAbsorbedAmunt(time);
    float progress;
    if (start > endTime)
        progress = 1.0f - InverseLerp(endTime, start, time, false);
    else if (time > start)
        progress = (time - start) / duration;
    else
        progress = 0.0f;
    return mass * progress * (absorbedMass / mass);
}
