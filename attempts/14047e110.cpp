// address: 0x14047e110
// name: UCepWeatherComponent::Unknown_14047e110
// attempt: 48 of 447 bytes right, 39 of 106 instructions match
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"
#include "types/UDayConditionsLogger_UE.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline float BlendAlpha(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

// Writes the factor values from column on into the logger, blending the second half into the logger's own values.
void UCepWeatherComponent::Unknown_14047e110(UDayConditionsLogger_UE* logger, UDayConditionsLogger_UE* nextLogger,
                                             int32 column, int32 index)
{
    int32 count = (int32)rootHandler->currentFactors->factorFloats.Data[column - 1];
    if (count <= 0)
        return;
    float half = count * 0.5f;
    for (int32 i = 0; i < count; ++i)
    {
        float value = rootHandler->currentFactors->factorFloats.Data[column + i];
        if (i >= half)
            value = Lerp(value, logger->vals.Data[index], BlendAlpha(half, (float)count, (float)i));
        logger->SetValueByIndex(index, value);
        ++index;
        if (index >= logger->hoursCount * logger->markupsPerHour)
        {
            logger = nextLogger;
            index = 0;
        }
    }
}
