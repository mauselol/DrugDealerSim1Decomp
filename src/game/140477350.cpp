// address: 0x140477350
// name: AWorldTimeAndConditions::GetCurrentIntHour
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

int32 AWorldTimeAndConditions::GetCurrentIntHour()
{
    if (timeProfileInstance)
        return timeProfileInstance->iHour;
    return 0;
}
