// address: 0x140488300
// name: UCepWeatherComponent::RecoverDataSnapshot
// uses: UCepWeatherComponent::Unknown_14047e110 = 0x14047e110
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"
#include "types/UDayConditionsLogger_UE.h"

static inline int32 MarkupIndex(const UDayConditionsLogger_UE* logger, float hour)
{
    int32 hours = 0;
    while (hour > 1.0f)
    {
        hour += -1.0f;
        ++hours;
    }
    int32 markups = 0;
    while (hour > logger->markupHourStep)
    {
        hour -= logger->markupHourStep;
        ++markups;
    }
    return hours * logger->markupsPerHour + markups;
}

void UCepWeatherComponent::RecoverDataSnapshot()
{
    const float* saved = rootHandler->currentFactors->factorFloats.Data;
    int32 today = (int32)saved[196];
    int32 hour = (int32)saved[197];
    int32 tomorrow = today + 1;
    while (today >= yearDaysLen)
        today -= yearDaysLen;
    while (tomorrow >= yearDaysLen)
        tomorrow -= yearDaysLen;

    {
        UDayConditionsLogger_UE* logger = rootHandler->seasonClouds.Data[today];
        UDayConditionsLogger_UE* next = rootHandler->seasonClouds.Data[tomorrow];
        Unknown_14047e110(logger, next, 200, MarkupIndex(logger, (float)hour));
    }
    {
        UDayConditionsLogger_UE* logger = rootHandler->seasonRainDetails.Data[today];
        UDayConditionsLogger_UE* next = rootHandler->seasonRainDetails.Data[tomorrow];
        Unknown_14047e110(logger, next, 250, MarkupIndex(logger, (float)hour));
    }
    {
        UDayConditionsLogger_UE* logger = rootHandler->seasonHeatProfile.Data[today];
        UDayConditionsLogger_UE* next = rootHandler->seasonHeatProfile.Data[tomorrow];
        Unknown_14047e110(logger, next, 300, MarkupIndex(logger, (float)hour));
    }
    {
        UDayConditionsLogger_UE* logger = rootHandler->seasonClouds.Data[today];
        UDayConditionsLogger_UE* next = rootHandler->seasonClouds.Data[tomorrow];
        Unknown_14047e110(logger, next, 350, MarkupIndex(logger, (float)hour));
    }
}
