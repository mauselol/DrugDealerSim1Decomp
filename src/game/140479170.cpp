// address: 0x140479170
// name: AActiveSubstance::GetPurityFactorIn
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"

float Lerp(float a, float b, float alpha);

static inline float InverseLerpUnclamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - (value - to) / (from - to);
    return (value - from) / (to - from);
}

float AActiveSubstance::GetPurityFactorIn(float purity)
{
    float alpha = InverseLerpUnclamped(neutralPurityPoint, goodPurityPoint, purity);

    pruityDebug = Lerp(1.0f, 2.0f, alpha);
    return pruityDebug;
}
