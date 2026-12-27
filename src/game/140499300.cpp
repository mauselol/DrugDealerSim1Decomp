// address: 0x140499300
// name: ATimeProfile::setDayHourMinuteTime
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATimeProfile.h"

void ATimeProfile::setDayHourMinuteTime(int32 day, int32 hour, int32 minute)
{
    iDay = day;
    iHour = hour;
    iMinute = minute;
    iSec = 0;
    NormalizeTime();
}
