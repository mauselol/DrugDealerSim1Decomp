// address: 0x140477270
// name: AWorldTimeAndConditions::GetCurrentFogLevel
// uses: AWorldTimeAndConditions::ApplyEarlyNiceWeather = 0x140474ed0
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetCurrentFogLevel()
{
    if (currentFactors->fogState == 1)
        return ApplyEarlyNiceWeather(currentFactors->fogLevel, earlyWSFogLevel);
    return 0.0f;
}
