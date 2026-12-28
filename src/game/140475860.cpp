// address: 0x140475860
// name: AWorldTimeAndConditions::GetAnyTimeCloudsSunFactor
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
#include "types/AWorldTimeAndConditions.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"

// Parameter names index and hour are ours.
float AWorldTimeAndConditions::GetAnyTimeCloudsSunFactor(int32 index, float hour)
{
    UDayConditionsLogger_UE* logger = weatherProfileInstance->rootHandler->seasonClouds.Data[index];
    float clouds = logger->GetValueByHour(hour, true);
    if (clouds <= 1.5f)
    {
        if (clouds <= 0.0f)
            return 0.0f;
        if (clouds >= 1.5f)
            return 0.7f;
        float t = clouds / 1.5f;
        if (t <= 0.0f)
            return 0.0f;
        if (t >= 1.0f)
            return 0.7f;
        return t * 0.7f;
    }
    if (clouds >= 3.0f)
        return 0.95f;
    float t = (clouds - 1.5f) / 1.5f;
    if (t <= 0.0f)
        return 0.7f;
    if (t >= 1.0f)
        return 0.95f;
    return 0.7f + t * 0.25f;
}
