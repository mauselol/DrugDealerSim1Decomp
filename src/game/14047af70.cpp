// address: 0x14047af70
// name: UDayConditionsLogger_UE::GetValueByHour
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UDayConditionsLogger_UE.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (!(to >= from))
    {
        return 1.0f - InverseLerp(to, from, value, false);
    }
    if (!(value > from))
    {
        return 0.0f;
    }
    if (value >= to)
    {
        return 1.0f;
    }
    return (value - from) / (to - from);
}

float UDayConditionsLogger_UE::GetValueByHour(float hour, bool interpolate)
{
    tempDebProgress = hour;
    float rem = hour;
    int32 hourIndex = 0;
    while (rem > 1.0f)
    {
        rem -= 1.0f;
        hourIndex++;
    }
    int32 subIndex = 0;
    while (rem > markupHourStep)
    {
        rem -= markupHourStep;
        subIndex++;
    }
    ttIndex1 = (float)(hourIndex * markupsPerHour + subIndex);
    int32 idx1 = (int32)ttIndex1;
    if (interpolate == true)
    {
        int32 totalCount = hoursCount * markupsPerHour;
        int32 next = idx1 + 1;
        while (next >= totalCount)
        {
            next -= totalCount;
        }
        ttIndex2 = (float)next;
        int32 idx2 = (int32)ttIndex2;
        float alpha = InverseLerpClamped(0.0f, markupHourStep, hour - (float)idx1 * markupHourStep);
        return Lerp(vals.Data[idx1], vals.Data[idx2], alpha);
    }
    return vals.Data[idx1];
}
