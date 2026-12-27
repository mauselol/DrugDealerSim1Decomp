// address: 0x1404777e0
// name: AWorldTimeAndConditions::GetCurrentSunPower
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentSunPower()
{
    return currentFactors->sunPower;
}
