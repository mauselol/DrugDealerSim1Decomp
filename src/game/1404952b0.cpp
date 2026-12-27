// address: 0x1404952b0
// name: UCepWeatherComponent::YearDay
#include "types/UCepWeatherComponent.h"
#include "types/ATimeProfile.h"

int32 UCepWeatherComponent::YearDay()
{
    if (currentTimeInstance != nullptr)
    {
        float day = (float)currentTimeInstance->iDay;
        float yearDays = (float)yearDaysLen;
        while (day >= yearDays)
            day -= yearDays;
        return (int32)day;
    }
    return 0;
}
