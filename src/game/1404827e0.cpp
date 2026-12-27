// address: 0x1404827e0
// name: UCepWeatherComponent::NextYearDay
#include "types/UCepWeatherComponent.h"

int32 UCepWeatherComponent::NextYearDay(int32 day, int32 step)
{
    if (step == 0)
        step = 1;

    int32 next = day + step;
    if (step > 0)
    {
        while (next >= yearDaysLen)
            next -= yearDaysLen;
    }
    else
    {
        while (next < 0)
            next += yearDaysLen;
    }
    return next;
}
