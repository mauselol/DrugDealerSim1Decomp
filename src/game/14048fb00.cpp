// address: 0x14048fb00
// name: AWorldTimeAndConditions::StartFog
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

void AWorldTimeAndConditions::StartFog()
{
    currentFactors->fogState = true;
}
