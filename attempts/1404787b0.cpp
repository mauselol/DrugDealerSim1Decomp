// address: 0x1404787b0
// name: ASeasonAstralProfile::GetHeatPower
// attempt: 16 of 16 bytes right, 4 of 5 instructions match
#include "types/ASeasonAstralProfile.h"
#include "types/AAstralProfile.h"

float ASeasonAstralProfile::GetHeatPower()
{
    AAstralProfile* star = manipulationAstralObject;
    if (!star)
        return 0.0f;
    float power = 0.0f;
    if (star->isEmmitingEnergy == true)
        power = star->heatEmmitingPerc * star->emmitPower;
    return 1.0f / power;
}
