// address: 0x140477bf0
// name: UAbsorbedSubstanceComp::GetDecompositedAmount
// uses: UAbsorbedSubstanceComp::GetAbsorbedAmunt = 0x140475420
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>

float InverseLerp(float from, float to, float value, bool unbound);

float UAbsorbedSubstanceComp::GetDecompositedAmount(float time)
{
    float start = takenTime;
    float duration = (calcRateDecomposition + calcRateAbsorption) * (1.0f / 24.0f);
    float endTime = start + duration;
    if (time < start)
        return 0.0f;
    if (time >= endTime)
        return _mm_cvtss_f32(_mm_load_ss(&takenMass));

    float mass = _mm_cvtss_f32(_mm_load_ps1(&takenMass));
    float absorbedMass = GetAbsorbedAmunt(time);
    float fraction = absorbedMass / mass;
    float progress;
    if (start > endTime)
        progress = 1.0f - InverseLerp(endTime, start, time, false);
    else if (time <= start)
        progress = 0.0f;
    else
        progress = (time - start) / duration;
    return mass * progress * fraction;
}
