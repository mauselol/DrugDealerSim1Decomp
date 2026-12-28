// address: 0x14046d8a0
// name: AWorldTimeAndConditions::CalcSunRaysAngle
// attempt: 49 of 754 bytes right, 33 of 161 instructions match
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UWTACFactorsComponent.h"

float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool unbound);

static __forceinline float InlineInverseLerp(float from, float to, float value)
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

static __forceinline float InlineLerp(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    return from + (to - from) * amount;
}

void AWorldTimeAndConditions::CalcSunRaysAngle()
{
    if (currentFactors->sunVisibility == true)
    {
        float angle = InlineLerp(0.0f, 360.0f, InlineInverseLerp(-1.0f, 1.0f, currentFactors->sunOrbit)) - 90.0f;
        float orbitAngle = currentFactors->sunOrbitAngle;
        if (timeProfileInstance)
        {
            timeProfileInstance->dayFloatResult();
        }
        float margin = weatherProfileInstance->sunCeremonyDegMargin;
        float blend;
        if (angle < 90.0f)
        {
            if (angle >= 0.0f)
            {
                currentFactors->sunRaysAngle = Lerp(0.0f, orbitAngle, InlineInverseLerp(0.0f, 90.0f, angle));
                blend = 1.0f;
            }
            else
            {
                blend = InlineInverseLerp(-margin, 0.0f, angle);
                float amount = margin * (1.0f / 90.0f) * blend;
                currentFactors->sunRaysAngle = -Lerp(0.0f, orbitAngle, amount);
                unknown_48c += (int32)amount;
            }
        }
        else if (angle <= 270.0f)
        {
            float amount = InlineInverseLerp(90.0f, 180.0f, angle);
            currentFactors->sunRaysAngle = Lerp(orbitAngle, 0.0f, amount);
            unknown_48c += (int32)amount;
            blend = 1.0f;
        }
        else if (angle < margin + 270.0f)
        {
            blend = InlineInverseLerp(180.0f, margin + 180.0f, angle);
            float amount = margin * (1.0f / 90.0f) * blend;
            currentFactors->sunRaysAngle = -Lerp(0.0f, orbitAngle, amount);
            unknown_48c += (int32)amount;
        }
        else
        {
            currentFactors->sunRaysAngle = -90.0f;
            blend = 0.0f;
        }
        unknown_48c++;
        unknown_490 = blend;
    }
}
