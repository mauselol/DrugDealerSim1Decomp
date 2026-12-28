// address: 0x140475930
// name: AWorldTimeAndConditions::GetAnyTimeSunPower
// attempt: 214 of 548 bytes right, 89 of 135 instructions match
// uses: AWorldTimeAndConditions::GetAnyTimeCloudsSunFactor = 0x140475860
// uses: AWorldTimeAndConditions::GetSunPowerAfterBounced = 0x140479c50
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/AWorldTimeAndConditions.h"
#include "types/UCepWeatherComponent.h"
#include "types/UWTACFactorsComponent.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static __forceinline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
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

static __forceinline float BouncedSunPower(float angle)
{
    float direct = 0.0f;
    float reflected = 0.0f;
    if (angle <= 0.0f)
    {
        reflected = 0.0f;
        direct = 0.0f;
    }
    else
    {
        if (angle >= 1.0f / 0.016f)
            direct = 1.0f;
        else
            direct = angle * 0.016f;
        if (angle >= 90.0f)
            reflected = 0.5f;
        else
            reflected = angle * (1.0f / 180.0f);
    }
    return direct + reflected;
}

float AWorldTimeAndConditions::GetAnyTimeSunPower(int32 index, float hour)
{
    UCepWeatherComponent* weather = weatherProfileInstance;
    int32 days = weather->yearDaysLen;
    while (index < 0)
        index += days;
    while (index >= days)
        index -= days;

    float sunrise = weather->sunDataSunrises.Data[index];
    float sunset = weather->sunDataSunsets.Data[index];
    if (hour < sunrise || hour > sunset)
        return 0.0f;

    float noon = weather->sunDataNoons.Data[index];
    UWTACFactorsComponent* factors = currentFactors;
    float angle = factors->sunOrbitAngle;
    if (hour == noon)
    {
        float distance = factors->sunOrbitDistance;
        float clouds = GetAnyTimeCloudsSunFactor(index, hour);
        float power = GetSunPowerAfterBounced(angle);
        return clouds * (distance * distance * distance) * power;
    }

    float progress;
    if (hour < noon)
        progress = InverseLerpClamped(sunrise, noon, hour);
    else
        progress = 1.0f - InverseLerpClamped(noon, sunset, hour);

    float distance = factors->sunOrbitDistance;
    float bounced = BouncedSunPower(Lerp(0.0f, angle, progress));
    float clouds = GetAnyTimeCloudsSunFactor(index, hour);
    return clouds * distance * (bounced * distance * distance);
}
