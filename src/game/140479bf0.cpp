// address: 0x140479bf0
// name: AWorldTimeAndConditions::GetSunPower
// uses: AWorldTimeAndConditions::GetCurrentCloudsLevel = 0x140476d00
#include "types/AWorldTimeAndConditions.h"
#include "types/AAstralProfile.h"

float AWorldTimeAndConditions::GetSunPower()
{
    if (!sunBaseInstance) {
        return 2000.0f;
    }
    if (sunBaseInstance->isEmmitingEnergy == true) {
        return (1.0f - GetCurrentCloudsLevel()) * sunBaseInstance->emmitPower;
    }
    return 0.0f;
}
