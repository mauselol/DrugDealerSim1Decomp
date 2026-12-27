// address: 0x140477230
// name: AWorldTimeAndConditions::GetCurrentFloatMinute
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetCurrentFloatMinute()
{
    if (timeProfileInstance)
        return (float)(int32)timeProfileInstance->iSec * (1.0f / 60.0f) + (float)timeProfileInstance->iMinute;
    return 0.0f;
}
