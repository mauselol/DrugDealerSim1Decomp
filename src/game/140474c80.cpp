// address: 0x140474c80
// name: AWorldTimeAndConditions::EndFog
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

void AWorldTimeAndConditions::EndFog()
{
    currentFactors->fogState = false;
}
