// address: 0x140479170
// name: AActiveSubstance::GetPurityFactorIn
// uses: Lerp = 0x140495e80
#include "types/AActiveSubstance.h"

float Lerp(float a, float b, float alpha);

float AActiveSubstance::GetPurityFactorIn(float purity)
{
    float alpha;
    if (goodPurityPoint < neutralPurityPoint)
        alpha = 1.0f - (purity - goodPurityPoint) / (neutralPurityPoint - goodPurityPoint);
    else
        alpha = (purity - neutralPurityPoint) / (goodPurityPoint - neutralPurityPoint);

    pruityDebug = Lerp(1.0f, 2.0f, alpha);
    return pruityDebug;
}
