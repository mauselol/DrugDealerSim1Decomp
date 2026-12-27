// address: 0x140478ec0
// name: AWorldTimeAndConditions::GetMoonOrbitProgress
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetMoonOrbitProgress()
{
    return currentFactors->moonOrbitProgress;
}
