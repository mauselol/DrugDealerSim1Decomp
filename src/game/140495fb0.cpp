// address: 0x140495fb0
// name: AAstralProfile::heatPower
#include "types/AAstralProfile.h"

float AAstralProfile::heatPower()
{
    if (isEmmitingEnergy == true)
        return heatEmmitingPerc * emmitPower;
    return 0.0f;
}
