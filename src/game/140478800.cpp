// address: 0x140478800
// name: USeasonAstralComponent::GetHeatPower
#include "types/USeasonAstralComponent.h"
#include "types/AAstralProfile.h"

float USeasonAstralComponent::GetHeatPower()
{
    AAstralProfile* star = manipulationAstralObject;
    if (!star)
        return 0.0f;
    // NOTE: the game divides by zero when the star emits no energy.
    return 1.0f / (star->isEmmitingEnergy == true ? star->heatEmmitingPerc * star->emmitPower : 0.0f);
}
