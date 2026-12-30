// address: 0x14047e110
// name: UCepWeatherComponent::Unknown_14047e110
// attempt: 431 of 447 bytes right, 91 of 106 instructions match
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"
#include "types/UDayConditionsLogger_UE.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

static inline void RestoreMarkups(UCepWeatherComponent* weather, UDayConditionsLogger_UE* currentLogger,
    UDayConditionsLogger_UE* nextLogger, int32 column, int32 markup, int32 count)
{
    float to = (float)count;
    float half = to * 0.5f;
    for (int32 i = 0; i < count; ++i)
    {
        float value = weather->rootHandler->currentFactors->factorFloats.Data[column + i];
        if (i < half)
            currentLogger->SetValueByIndex(markup, value);
        else
        {
            const float* loggerVals = currentLogger->vals.Data;
            float amount = InverseLerpClamped(half, to, (float)i);
            currentLogger->SetValueByIndex(markup, Lerp(value, loggerVals[markup], amount));
        }

        ++markup;
        if (markup >= currentLogger->hoursCount * currentLogger->markupsPerHour)
        {
            markup = 0;
            currentLogger = nextLogger;
        }
    }
}

void UCepWeatherComponent::Unknown_14047e110(UDayConditionsLogger_UE* logger, UDayConditionsLogger_UE* nextLogger,
    int32 column, int32 index)
{
    int32 count = (int32)rootHandler->currentFactors->factorFloats.Data[column - 1];
    if (count > 0)
        RestoreMarkups(this, logger, nextLogger, column, index, count);
}
