// address: 0x140474c90
// name: AWorldTimeAndConditions::EndRain
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

void AWorldTimeAndConditions::EndRain()
{
    UWTACFactorsComponent* factors = currentFactors;
    factors->isRaining = false;
    factors->rainValue = 0.0f;
}
