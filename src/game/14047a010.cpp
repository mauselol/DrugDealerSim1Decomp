// address: 0x14047a010
// name: UHumanoidComponent::GetToleranceFactorIn
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UHumanoidComponent.h"
#include "types/AActiveSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

float UHumanoidComponent::GetToleranceFactorIn(class AActiveSubstance* substance, float toleranceLevel)
{
    float alpha = toleranceLevel;
    float fullTolerance = substance->fullToleranceAchiveIn;
    if (fullTolerance < 0.0f)
    {
        alpha = 1.0f - InverseLerp(fullTolerance, 0.0f, toleranceLevel, false);
    }
    else if (alpha <= 0.0f)
    {
        alpha = 0.0f;
    }
    else
    {
        if (alpha >= fullTolerance)
        {
            alpha = 1.0f;
        }
        else
        {
            alpha = alpha / fullTolerance;
        }
    }
    return Lerp(0.0f, substance->maxToleranceFactor, alpha);
}
