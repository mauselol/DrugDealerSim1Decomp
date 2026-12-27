// address: 0x140477350
// name: AWorldTimeAndConditions::GetCurrentIntHour
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

int32 AWorldTimeAndConditions::GetCurrentIntHour()
{
    if (timeProfileInstance)
        return timeProfileInstance->iHour;
    return 0;
}
