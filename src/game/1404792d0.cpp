// address: 0x1404792d0
// name: UAbsorbedSubstanceComp::GetQualityFactor
// uses: Lerp = 0x140495e80
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BaseFactors.h"
#include "types/AActiveSubstance.h"

float Lerp(float a, float b, float alpha);

float UAbsorbedSubstanceComp::GetQualityFactor()
{
    float quality = takenBase->Quality;
    float good = drugPointer->goodQualityPoint;
    float neutral = drugPointer->neutralQualityPoint;
    float alpha;
    if (good < neutral)
        alpha = 1.0f - (quality - good) / (neutral - good);
    else
        alpha = (quality - neutral) / (good - neutral);

    return Lerp(1.0f, 2.0f, alpha);
}
