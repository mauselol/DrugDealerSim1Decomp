// address: 0x140479340
// name: AActiveSubstance::GetQualityFactorIn
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"

float Lerp(float a, float b, float alpha);

float AActiveSubstance::GetQualityFactorIn(float quality)
{
    float alpha;
    if (goodQualityPoint < neutralQualityPoint)
        alpha = 1.0f - (quality - goodQualityPoint) / (neutralQualityPoint - goodQualityPoint);
    else
        alpha = (quality - neutralQualityPoint) / (goodQualityPoint - neutralQualityPoint);

    return Lerp(1.0f, 2.0f, alpha);
}
