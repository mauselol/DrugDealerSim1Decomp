// address: 0x14047e110
// name: UCepWeatherComponent::Unknown_14047e110
// attempt: 39 of 447 bytes right, 60 of 106 instructions match
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"
#include "types/UDayConditionsLogger_UE.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline auto valueResult(float value, float to)
{
    return value >= to;
}

static __forceinline float BlendAlpha(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    return !(valueResult(value, to)) ? (value - from) / (to - from) : 1.0f;
}

// Writes the factor values from column on into the logger, blending the second half into the logger's own values.
void UCepWeatherComponent::Unknown_14047e110(UDayConditionsLogger_UE* logger, UDayConditionsLogger_UE* nextLogger,
int32 column, int32 index)
{
    int32 count = (int32)rootHandler->currentFactors->factorFloats.Data[column - 1];
    if (count <= 0)
        return;
    float half = count * 0.5f;
    {
        uint64 i = 0;
        while (i < count)
        {
            float value = rootHandler->currentFactors->factorFloats.Data[i + column];
            if (i >= half)
                value = Lerp(value, logger->vals.Data[index], BlendAlpha(half, (float)count, (float)i));
            logger->SetValueByIndex(index, value);

            ++index;
            ++i;
            if (index >= logger->hoursCount * logger->markupsPerHour)
            {
                logger = nextLogger;
                index = 0;
            }

        }
    }
}
