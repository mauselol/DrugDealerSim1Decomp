// address: 0x1404999d0
// name: ATimeProfile::NormalizeTime
#include "types/ATimeProfile.h"

void ATimeProfile::NormalizeTime()
{
    while (iSec >= 60.0f)
    {
        iSec -= 60.0f;
        iMinute++;
    }
    while (iSec < 0.0f)
    {
        iSec += 60.0f;
        iMinute--;
    }
    while (iMinute >= 60)
    {
        iMinute -= 60;
        iHour++;
    }
    while (iMinute < 0)
    {
        iMinute += 60;
        iHour--;
    }
    while (iHour >= 24)
    {
        iHour -= 24;
        iDay++;
    }
    while (iHour < 0)
    {
        iHour += 24;
        iDay--;
    }
    if (iDay < 0)
        iDay = 0;
}
