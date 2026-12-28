// address: 0x1404787b0
// name: ASeasonAstralProfile::GetHeatPower
#include "types/ASeasonAstralProfile.h"
#include "types/AAstralProfile.h"

float ASeasonAstralProfile::GetHeatPower()
{
    AAstralProfile* star = manipulationAstralObject;
    if (!star)
        return 0.0f;
    // NOTE: the game divides by zero when the star emits no energy.
    return 1.0f / (star->isEmmitingEnergy == true ? star->heatEmmitingPerc * star->emmitPower : 0.0f);
}
