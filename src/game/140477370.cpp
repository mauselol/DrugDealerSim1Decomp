// address: 0x140477370
// name: AWorldTimeAndConditions::GetCurrentIntMinute
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

int32 AWorldTimeAndConditions::GetCurrentIntMinute()
{
    if (timeProfileInstance)
        return timeProfileInstance->iMinute;
    return 0;
}
