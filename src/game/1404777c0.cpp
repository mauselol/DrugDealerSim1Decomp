// address: 0x1404777c0
// name: AWorldTimeAndConditions::GetCurrentSunDistance
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentSunDistance()
{
    return currentFactors->sunOrbitDistance;
}
