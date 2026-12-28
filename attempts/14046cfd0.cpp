// address: 0x14046cfd0
// name: AWorldTimeAndConditions::CalcInteraction
// attempt: 371 of 372 bytes right, 84 of 85 instructions match
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
// uses: AWorldTimeAndConditions::GetCurrentCloudsLevel = 0x140476d00
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UWTACFactorsComponent.h"

static inline float WrapDayFloat(float day, UCepWeatherComponent* weather)
{
    float length = (float)weather->yearDaysLen;
    if (day >= length)
    {
        do
            day -= length;
        while (day >= length);
    }
    return day;
}

static inline uint32 PreviousDay(int32 day, UCepWeatherComponent* weather)
{
    int32 previous = day - 1;
    while (previous < 0)
        previous += weather->yearDaysLen;
    return (uint32)previous;
}

static inline void SetRain(UWTACFactorsComponent* factors, bool raining, float value)
{
    factors->isRaining = raining;
    factors->rainValue = value;
}

void AWorldTimeAndConditions::CalcInteraction()
{
    if (timeProfileInstance)
        timeProfileInstance->dayFloatResult();
    UCepWeatherComponent* weather = weatherProfileInstance;
    ATimeProfile* time = weather->currentTimeInstance;
    int32 day = time ? (int32)WrapDayFloat((float)time->iDay, weather) : 0;
    float hour = GetCurrentFloatHour();
    int64 index = day;
    if (weather->seasonRainSet.Data[index] == true)
    {
        if (hour >= weather->seasonRainStartHour.Data[index] && hour <= weather->seasonRainEndHour.Data[index])
        {
            if (!currentFactors->isRaining)
                SetRain(currentFactors, true, 0.01f);
            else
            {
                UDayConditionsLogger_UE* logger = weather->rootHandler->seasonRainDetails.Data[index];
                currentFactors->rainValue = logger->GetValueByHour(GetCurrentFloatHour(), true);
            }
        }
        else if (hour <= weather->seasonRainEndHour.Data[index] && currentFactors->isRaining == true)
            SetRain(currentFactors, false, 0.0f);
    }
    UCepWeatherComponent* current = weatherProfileInstance;
    uint32 previous = PreviousDay(day, current);
    if (*(index + current->seasonFogSet.Data) == true || *(previous + current->seasonFogSet.Data) == true)
        GetCurrentCloudsLevel();
}
