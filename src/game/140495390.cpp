// address: 0x140495390
// name: UCepWeatherComponent::YearPassed
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: InverseLerp = 0x140499230
#include "types/UCepWeatherComponent.h"
#include "types/ATimeProfile.h"

float InverseLerp(float from, float to, float value, bool unbound);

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
    // Only right for from == 0, the one way it is called here; writing out (value - from) / (to - from) does not match.
    return value / to;
}

float UCepWeatherComponent::YearPassed()
{
    if (currentTimeInstance)
    {
        float curDay = currentTimeInstance->dayFloatResult();
        float yearLen = (float)yearDaysLen;
        while (curDay > yearLen)
        {
            curDay -= yearLen;
        }
        return InverseLerpClamped(0.0f, yearLen, curDay);
    }
    return 0.0f;
}
