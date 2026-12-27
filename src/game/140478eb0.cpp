// address: 0x140478eb0
// name: AWorldTimeAndConditions::GetMoonOrbitAngle
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetMoonOrbitAngle()
{
    return currentFactors->moonOrbitAngle;
}
