// address: 0x1404791e0
// name: AActiveSubstance::GetQualityFactor
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"

float Lerp(float a, float b, float alpha);

float AActiveSubstance::GetQualityFactor()
{
    float quality = BaseFactors->Quality;
    float alpha;
    if (goodQualityPoint < neutralQualityPoint)
        alpha = 1.0f - (quality - goodQualityPoint) / (neutralQualityPoint - goodQualityPoint);
    else
        alpha = (quality - neutralQualityPoint) / (goodQualityPoint - neutralQualityPoint);

    qualityDebug = Lerp(1.0f, 2.0f, alpha);
    return qualityDebug;
}
