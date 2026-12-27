// address: 0x140477390
// name: AWorldTimeAndConditions::GetCurrentIntSeconds
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

int32 AWorldTimeAndConditions::GetCurrentIntSeconds()
{
    if (timeProfileInstance)
        return (int32)timeProfileInstance->iSec;
    return 0;
}
