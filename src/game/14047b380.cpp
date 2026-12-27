// address: 0x14047b380
// name: AWorldTimeAndConditions::HasFog
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

bool AWorldTimeAndConditions::HasFog()
{
    return currentFactors->fogState;
}
