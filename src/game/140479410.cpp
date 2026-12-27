// address: 0x140479410
// name: AWorldTimeAndConditions::GetRainValue
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
// uses: AWorldTimeAndConditions::ApplyEarlyNiceWeather = 0x140474ed0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UWTACFactorsComponent.h"

static inline UDayConditionsLogger_UE* GetRainLogger(AWorldTimeAndConditions* wtac, int32 index)
{
    return wtac->seasonRainDetails.Data[index];
}

float AWorldTimeAndConditions::GetRainValue()
{
    float hour = GetCurrentFloatHour();
    int32 dayIndex;
    if (weatherProfileInstance->currentTimeInstance) {
        float day = (float)weatherProfileInstance->currentTimeInstance->iDay;
        float yearLen = (float)weatherProfileInstance->yearDaysLen;
        while (day >= yearLen) {
            day -= yearLen;
        }
        dayIndex = (int32)day;
    } else {
        dayIndex = 0;
    }
    float rain = GetRainLogger(weatherProfileInstance->rootHandler, dayIndex)->GetValueByHour(hour, true);
    currentFactors->rainValue = rain;
    return ApplyEarlyNiceWeather(rain, earlyWSRainLevel);
}
