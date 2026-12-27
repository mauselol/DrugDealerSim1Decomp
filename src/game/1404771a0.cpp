// address: 0x1404771a0
// name: AWorldTimeAndConditions::GetCurrentFloatDay
// uses: ATimeProfile::dayFloatResult = 0x140495e10
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

float AWorldTimeAndConditions::GetCurrentFloatDay()
{
    if (timeProfileInstance)
        return timeProfileInstance->dayFloatResult();
    return 0.0f;
}
