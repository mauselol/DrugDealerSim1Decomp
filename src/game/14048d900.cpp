// address: 0x14048d900
// name: UCepWeatherComponent::SaveDataSnapshot
// uses: sub_1404902b0 = 0x1404902b0
#include "types/UCepWeatherComponent.h"
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UWTACFactorsComponent.h"

void sub_1404902b0(UCepWeatherComponent* self, UDayConditionsLogger_UE* logger, UDayConditionsLogger_UE* next, int32 outIndex, int32 start);

static inline int32 WrapDay(int32 day, int32 yearDaysLen)
{
    while (day >= yearDaysLen)
        day -= yearDaysLen;
    return day;
}

static inline int32 MarkupIndex(const UDayConditionsLogger_UE* logger, float time)
{
    int32 hours = 0;
    while (time > 1.0f)
    {
        time += -1.0f;
        ++hours;
    }
    int32 markups = 0;
    while (time > logger->markupHourStep)
    {
        time -= logger->markupHourStep;
        ++markups;
    }
    return hours * logger->markupsPerHour + markups;
}

void UCepWeatherComponent::SaveDataSnapshot()
{
    int32 day = currentTimeInstance->iDay;
    int32 nextDay = day + 1;
    int32 today = WrapDay(day, yearDaysLen);
    int32 tomorrow = WrapDay(nextDay, yearDaysLen);
    float hour = (float)currentTimeInstance->iHour;
    float minute = (float)currentTimeInstance->iMinute;

    rootHandler->currentFactors->factorFloats.Data[196] = (float)day;
    rootHandler->currentFactors->factorFloats.Data[197] = hour;
    rootHandler->currentFactors->factorFloats.Data[198] = minute;

    UDayConditionsLogger_UE* logger = rootHandler->seasonClouds.Data[today];
    UDayConditionsLogger_UE* next = rootHandler->seasonClouds.Data[tomorrow];
    sub_1404902b0(this, logger, next, 200, MarkupIndex(logger, hour));

    logger = rootHandler->seasonRainDetails.Data[today];
    next = rootHandler->seasonRainDetails.Data[tomorrow];
    sub_1404902b0(this, logger, next, 250, MarkupIndex(logger, hour));

    logger = rootHandler->seasonHeatProfile.Data[today];
    next = rootHandler->seasonHeatProfile.Data[tomorrow];
    sub_1404902b0(this, logger, next, 300, MarkupIndex(logger, hour));

    logger = rootHandler->seasonClouds.Data[today];
    next = rootHandler->seasonClouds.Data[tomorrow];
    sub_1404902b0(this, logger, next, 350, MarkupIndex(logger, hour));
}
