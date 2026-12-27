// address: 0x14047d5d0
// name: AWorldTimeAndConditions::IsCurrentlyRaining
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

bool AWorldTimeAndConditions::IsCurrentlyRaining()
{
    return currentFactors->isRaining;
}
