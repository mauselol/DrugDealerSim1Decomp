// address: 0x140478420
// name: UAbsorbedSubstanceComp::GetExcretedAmount
// attempt: 235 of 264 bytes right, 50 of 54 instructions match
// uses: UAbsorbedSubstanceComp::GetDecompositedAmount = 0x140477bf0
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>

float InverseLerp(float from, float to, float value, bool unbound);

float UAbsorbedSubstanceComp::GetExcretedAmount(float time)
{
    float duration = (calcRateDecomposition + calcRateAbsorption + calcRateExcretion) * (1.0f / 24.0f);
    float start = takenTime;
    float endTime = duration + start;
    if (time < start)
        return 0.0f;
    if (time >= endTime)
        return _mm_cvtss_f32(_mm_load_ss(&takenMass));

    float mass = _mm_cvtss_f32(_mm_load1_ps(&takenMass));
    float decomposedAmount = GetDecompositedAmount(time);
    float fraction = decomposedAmount / mass;
    float progress;
    if (start > endTime)
        progress = 1.0f - InverseLerp(endTime, start, time, false);
    else if (time <= start)
        progress = 0.0f;
    else
        progress = (time - start) / duration;
    return mass * progress * fraction;
}
