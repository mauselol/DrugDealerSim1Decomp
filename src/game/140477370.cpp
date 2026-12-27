// address: 0x140477370
// name: AWorldTimeAndConditions::GetCurrentIntMinute
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

int32 AWorldTimeAndConditions::GetCurrentIntMinute()
{
    if (timeProfileInstance)
        return timeProfileInstance->iMinute;
    return 0;
}
