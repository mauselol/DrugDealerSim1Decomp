// address: 0x140477330
// name: AWorldTimeAndConditions::GetCurrentIntDay
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

int32 AWorldTimeAndConditions::GetCurrentIntDay()
{
    if (timeProfileInstance)
        return timeProfileInstance->iDay;
    return 0;
}
