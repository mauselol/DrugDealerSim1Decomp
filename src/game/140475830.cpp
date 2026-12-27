// address: 0x140475830
// name: AWorldTimeAndConditions::GetAnyTimeCloudsLevel
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
#include "types/AWorldTimeAndConditions.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"

float AWorldTimeAndConditions::GetAnyTimeCloudsLevel(int32 index, float hour)
{
    UDayConditionsLogger_UE* logger = weatherProfileInstance->rootHandler->seasonClouds.Data[index];
    return logger->GetValueByHour(hour, true);
}
