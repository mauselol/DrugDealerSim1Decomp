// address: 0x140488300
// name: UCepWeatherComponent::RecoverDataSnapshot
// attempt: 354 of 591 bytes right, 118 of 152 instructions match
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

    UDayConditionsLogger_UE* logger = rootHandler->seasonClouds.Data[today];
    Unknown_14047e110(logger, rootHandler->seasonClouds.Data[tomorrow], 200, MarkupIndex(logger, (float)hour));
    logger = rootHandler->seasonRainDetails.Data[today];
    Unknown_14047e110(logger, rootHandler->seasonRainDetails.Data[tomorrow], 250, MarkupIndex(logger, (float)hour));
    logger = rootHandler->seasonHeatProfile.Data[today];
    Unknown_14047e110(logger, rootHandler->seasonHeatProfile.Data[tomorrow], 300, MarkupIndex(logger, (float)hour));
    logger = rootHandler->seasonClouds.Data[today];
    Unknown_14047e110(logger, rootHandler->seasonClouds.Data[tomorrow], 350, MarkupIndex(logger, (float)hour));
}
