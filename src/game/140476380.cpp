// address: 0x140476380
// name: AWorldTimeAndConditions::GetCalcSunDistanceFactor
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCalcSunDistanceFactor()
{
    float distance = currentFactors->sunOrbitDistance;
    return distance * distance * distance;
}
