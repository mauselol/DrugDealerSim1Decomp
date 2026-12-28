// address: 0x1404771c0
// name: AWorldTimeAndConditions::GetCurrentFloatHour
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

float AWorldTimeAndConditions::GetCurrentFloatHour()
{
    int32 hour;
    float seconds;
    if (timeProfileInstance != nullptr)
    {
        hour = timeProfileInstance->iHour;
        seconds = (float)(int32)timeProfileInstance->iSec * (1.0f / 60.0f) + (float)timeProfileInstance->iMinute;
    }
    else
    {
        hour = 0;
        seconds = 0.0f;
    }
    return seconds * (1.0f / 60.0f) + (float)hour;
}
