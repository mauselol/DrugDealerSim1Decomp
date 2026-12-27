// address: 0x140495270
// name: ACepWeatherProfile::YearDay
#include "types/ACepWeatherProfile.h"
#include "types/ATimeProfile.h"

int32 ACepWeatherProfile::YearDay()
{
    if (currentTimeInstance)
    {
        float curDay = (float)currentTimeInstance->iDay;
        float yearLen = (float)yearDaysLen;
        while (curDay > yearLen)
            curDay -= yearLen;
        return (int32)curDay;
    }
    return 0;
}
