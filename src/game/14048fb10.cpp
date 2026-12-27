// address: 0x14048fb10
// name: AWorldTimeAndConditions::StartRain
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

void AWorldTimeAndConditions::StartRain()
{
    UWTACFactorsComponent* factors = currentFactors;
    factors->isRaining = true;
    factors->rainValue = 0.01f;
}
