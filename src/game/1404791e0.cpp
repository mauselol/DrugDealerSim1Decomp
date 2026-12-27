// address: 0x1404791e0
// name: AActiveSubstance::GetQualityFactor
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

float AActiveSubstance::GetQualityFactor()
{
    float quality = BaseFactors->Quality;
    float alpha = InverseLerpUnclamped(neutralQualityPoint, goodQualityPoint, quality);

    qualityDebug = Lerp(1.0f, 2.0f, alpha);
    return qualityDebug;
}
