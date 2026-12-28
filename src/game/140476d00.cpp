// address: 0x140476d00
// name: AWorldTimeAndConditions::GetCurrentCloudsLevel
// uses: AWorldTimeAndConditions::ApplyEarlyNiceWeather = 0x140474ed0
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UWTACFactorsComponent.h"

static inline UDayConditionsLogger_UE* CloudLoggerOf(AWorldTimeAndConditions* wtac, int32 index)
{
    return wtac->seasonClouds.Data[index];
}

float AWorldTimeAndConditions::GetCurrentCloudsLevel()
{
    float hour = GetCurrentFloatHour();
    UCepWeatherComponent* weather = weatherProfileInstance;
    int32 dayIndex;
    if (weather->currentTimeInstance) {
        float day = (float)weather->currentTimeInstance->iDay;
        float yearLen = (float)weather->yearDaysLen;
        while (day >= yearLen)
            day -= yearLen;
        dayIndex = (int32)day;
    } else {
        dayIndex = 0;
    }

    float level = CloudLoggerOf(weather->rootHandler, dayIndex)->GetValueByHour(hour, true);
    currentFactors->cloudsLevel = level;
    cloudSampleHours.Data[cloudSampleIndex] = GetCurrentFloatHour();
    cloudSampleLevels.Data[cloudSampleIndex] = level;
    if (++cloudSampleIndex >= cloudSampleLimit)
        cloudSampleIndex = 0;
    return ApplyEarlyNiceWeather(level, earlyWSCloudsLevel);
}
