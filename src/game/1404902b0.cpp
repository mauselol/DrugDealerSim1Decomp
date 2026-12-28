// address: 0x1404902b0
// name: sub_1404902b0
// Saves how many markups follow, then their values from the given markup on. After the logger's last markup it goes on
// with the next day's logger. The names of the two limits in UCepWeatherComponent are guesses.
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UWTACFactorsComponent.h"

void sub_1404902b0(UCepWeatherComponent* self, UDayConditionsLogger_UE* logger, UDayConditionsLogger_UE* next, int32 outIndex, int32 start)
{
    int32 count = logger->markupsPerHour * self->maxSavedHours;
    if (count > self->maxSavedMarkups)
        count = self->maxSavedMarkups;
    if (count > logger->markupsPerHour * logger->hoursCount)
        count = logger->markupsPerHour * logger->hoursCount;
    self->rootHandler->currentFactors->factorFloats.Data[outIndex - 1] = (float)count;
    if (count <= 0)
        return;

    int32 markup = start;
    for (int32 i = 0; i < count; ++i)
    {
        self->rootHandler->currentFactors->factorFloats.Data[outIndex + i] = logger->vals.Data[markup];
        ++markup;
        if (markup >= logger->markupsPerHour * logger->hoursCount)
        {
            markup = 0;
            logger = next;
        }
    }
}
