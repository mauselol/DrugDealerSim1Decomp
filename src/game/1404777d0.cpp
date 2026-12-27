// address: 0x1404777d0
// name: AWorldTimeAndConditions::GetCurrentSunOrbit
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentSunOrbit()
{
    return currentFactors->sunOrbit;
}
