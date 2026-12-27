// address: 0x140474ed0
// name: AWorldTimeAndConditions::ApplyEarlyNiceWeather
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: InverseLerp = 0x140499230
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

float InverseLerp(float from, float to, float value, bool unbound);

float AWorldTimeAndConditions::ApplyEarlyNiceWeather(float normalValue, float earlyValue)
{
    if (earlyNiceWeatherEnabled == true)
    {
        return earlyValue;
    }
    if (earlyWSCeremonyEnd == true)
    {
        return normalValue;
    }

    int32 day;
    if (timeProfileInstance)
    {
        day = timeProfileInstance->iDay;
    }
    else
    {
        day = 0;
    }

    float currentAbsHour = GetCurrentFloatHour() + (float)day * 24.0f;
    float enabledAbsHour = (float)earlyWSEnabledDay * 24.0f + earlyWSEnabledHour;
    if (currentAbsHour >= earlyWSCeremonyHoursLength + enabledAbsHour)
    {
        earlyWSCeremonyEnd = true;
        return normalValue;
    }

    float elapsed = currentAbsHour - enabledAbsHour;
    float ceremonyHours = earlyWSCeremonyHoursLength;
    float alpha = 0.0f;
    if (ceremonyHours < 0.0f)
    {
        alpha = 1.0f - InverseLerp(ceremonyHours, 0.0f, elapsed, false);
    }
    else if (elapsed > 0.0f)
    {
        if (elapsed >= ceremonyHours)
        {
            alpha = 1.0f;
        }
        else
        {
            alpha = elapsed / ceremonyHours;
        }
    }
    return (1.0f - alpha) * earlyValue + alpha * normalValue;
}
