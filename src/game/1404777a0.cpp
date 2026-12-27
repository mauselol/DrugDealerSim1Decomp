// address: 0x1404777a0
// name: AWorldTimeAndConditions::GetCurrentStarsIntensity
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentStarsIntensity()
{
    return currentFactors->starsIntensity;
}
