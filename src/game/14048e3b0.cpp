// address: 0x14048e3b0
// name: AWorldTimeAndConditions::SetTime
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void AWorldTimeAndConditions::SetTime(int32 day, int32 hour, int32 minute)
{
    ATimeProfile* timeProfile = timeProfileInstance;
    timeProfile->iDay = day;
    timeProfile->iHour = hour;
    timeProfile->iMinute = minute;
    timeProfile->iSec = 0.0f;
    timeProfile->NormalizeTime();
}
