// address: 0x1404777b0
// name: AWorldTimeAndConditions::GetCurrentSunAngle
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentSunAngle()
{
    return currentFactors->sunOrbitAngle;
}
