// address: 0x140477330
// name: AWorldTimeAndConditions::GetCurrentIntDay
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

int32 AWorldTimeAndConditions::GetCurrentIntDay()
{
    if (timeProfileInstance)
        return timeProfileInstance->iDay;
    return 0;
}
