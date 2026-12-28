// address: 0x140478800
// name: USeasonAstralComponent::GetHeatPower
// attempt: 16 of 16 bytes right, 4 of 5 instructions match
#include "types/USeasonAstralComponent.h"
#include "types/AAstralProfile.h"

float USeasonAstralComponent::GetHeatPower()
{
    AAstralProfile* star = manipulationAstralObject;
    if (!star)
        return 0.0f;
    if (star->isEmmitingEnergy == true)
        return 1.0f / (star->heatEmmitingPerc * star->emmitPower);
    float power = 0.0f;
    return 1.0f / power;
}
