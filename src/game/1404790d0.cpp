// address: 0x1404790d0
// name: AActiveSubstance::GetPurityFactor
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"

float Lerp(float a, float b, float alpha);

float AActiveSubstance::GetPurityFactor()
{
    float purity = BaseFactors->purity;
    float good = goodPurityPoint;
    float neutral = neutralPurityPoint;
    float alpha;
    if (neutral > good)
        alpha = 1.0f - (purity - good) / (neutral - good);
    else
        alpha = (purity - neutral) / (good - neutral);

    return Lerp(1.0f, 2.0f, alpha);
}
