// address: 0x1404790d0
// name: AActiveSubstance::GetPurityFactor
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"

float Lerp(float a, float b, float alpha);

static inline float InverseLerpUnclamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - (value - to) / (from - to);
    return (value - from) / (to - from);
}

float AActiveSubstance::GetPurityFactor()
{
    float alpha = InverseLerpUnclamped(neutralPurityPoint, goodPurityPoint, BaseFactors->purity);
    return Lerp(1.0f, 2.0f, alpha);
}
