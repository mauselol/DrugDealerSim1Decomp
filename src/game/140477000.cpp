// address: 0x140477000
// name: UAbsorbedSubstanceComp::GetCurrentConcentration
// uses: UAbsorbedSubstanceComp::GetDecompositedAmount = 0x140477bf0
// uses: InverseLerp = 0x140499230
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>

float InverseLerp(float from, float to, float value, bool unbound);

static __forceinline float ExcretedAmount(UAbsorbedSubstanceComp* substance, float start, float end, float time)
{
    if (time < start) return 0.0f;
    float mass = _mm_cvtss_f32(_mm_load1_ps(&substance->takenMass));
    if (time >= end) return mass;
    float fraction = substance->GetDecompositedAmount(time) / mass;
    float progress;
    if (start > end)
        progress = 1.0f - InverseLerp(end, start, time, false);
    else if (time <= start)
        progress = 0.0f;
    else
        progress = (time - start) / (end - start);
    return mass * progress * fraction;
}

float UAbsorbedSubstanceComp::GetCurrentConcentration(float time)
{
    if (stillEffective == true)
    {
        tempCheckTime = (calcRateAbsorption + calcRateDecomposition + calcRateExcretion) / 24.0f;
        float start = takenTime;
        float end = start + tempCheckTime;
        if (end < time)
        {
            stillEffective = false;
            return 0.0f;
        }
        float decomposed = GetDecompositedAmount(time);
        return (decomposed - ExcretedAmount(this, start, end, time)) * MassToPowerFactor;
    }
    return 0.0f;
}
