// address: 0x140479340
// name: AActiveSubstance::GetQualityFactorIn
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"

float Lerp(float a, float b, float alpha);

static inline float InverseLerpUnclamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - (value - to) / (from - to);
    return (value - from) / (to - from);
}

float AActiveSubstance::GetQualityFactorIn(float quality)
{
    float alpha = InverseLerpUnclamped(neutralQualityPoint, goodQualityPoint, quality);

    return Lerp(1.0f, 2.0f, alpha);
}
