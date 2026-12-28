// address: 0x14047a010
// name: UHumanoidComponent::GetToleranceFactorIn
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UHumanoidComponent.h"
#include "types/AActiveSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

float UHumanoidComponent::GetToleranceFactorIn(AActiveSubstance* substance, float value)
{
    float alpha;
    if (substance->fullToleranceAchiveIn < 0.0f)
    {
        alpha = 1.0f - InverseLerp(substance->fullToleranceAchiveIn, 0.0f, value, false);
    }
    else if (value <= 0.0f)
    {
        alpha = 0.0f;
    }
    else if (value >= substance->fullToleranceAchiveIn)
    {
        alpha = 1.0f;
    }
    else
    {
        alpha = value / substance->fullToleranceAchiveIn;
    }
    return Lerp(0.0f, substance->maxToleranceFactor, alpha);
}
