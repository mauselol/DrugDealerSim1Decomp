// address: 0x140476cf0
// name: AWorldTimeAndConditions::GetCurrentBrightness
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentBrightness()
{
    return currentFactors->brightnessLevel;
}
