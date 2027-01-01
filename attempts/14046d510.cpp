// address: 0x14046d510
// name: AWorldTimeAndConditions::CalcSunPhysics
// attempt: 794 of 912 bytes right, 169 of 192 instructions match
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: AWorldTimeAndConditions::GetCurrentCloudsLevel = 0x140476d00
// uses: AWorldTimeAndConditions::GetSunLigthPower = 0x140479b30
// uses: EvalTimeCurve = 0x140498f30
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
// uses: sub_1404b1620 = 0x1404b1620
#include "types/AWorldTimeAndConditions.h"
#include "types/AAstralProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UWTACFactorsComponent.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);
float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool unbound);
void sub_1404b1620(AWorldTimeAndConditions* self);

static __forceinline float TimeFraction(float from, float to, float input)
{
    if (from > to) return 1.0f - InverseLerp(to, from, input, false);
    if (input <= from) return 0.0f;
    if (input >= to) return 1.0f;
    return (input - from) / (to - from);
}

static __forceinline float CenteredFraction(float from, float to, float input)
{
    if (input <= from)
        return -0.5f;
    if (input < to)
        return (input - from) / (to - from) - 0.5f;
    return 0.5f;
}

static __forceinline float BouncedSunPower(float angle)
{
    float direct = 0.0f;
    float reflected = 0.0f;
    if (angle > 0.0f)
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

static __forceinline void ShadowSettings(AWorldTimeAndConditions* self, bool& sunShadows, bool& moonShadows)
{
    float hour = self->GetCurrentFloatHour();
    const float* values = self->shadowCurveValues;
    float sunTime = EvalTimeCurve(hour, 0.0f, 24.0f, self->shadowCurveTimes, values, 5);
    sunShadows = sunTime >= self->sunrise_UltraSkyTime && !(sunTime > self->sunset_UltraSkyTime);
    float moonTime = EvalTimeCurve(self->GetCurrentFloatHour(), 0.0f, 24.0f, self->shadowCurveTimes, values, 5);
    moonShadows = !(moonTime > 400.0f) || moonTime >= 2000.0f;
}

void AWorldTimeAndConditions::CalcSunPhysics()
{
    bool sunShadows;
    bool moonShadows;
    ShadowSettings(this, sunShadows, moonShadows);
    if (sunShadows != sunReportedShadows || moonShadows != moonReportedShadows)
        sub_1404b1620(this);

    if (currentFactors->sunVisibility == true)
    {
        float angle = currentFactors->sunRaysAngle;
        float margin = weatherProfileInstance->sunCeremonyDegMargin;
        if (sunBaseInstance && sunBaseInstance->isEmmitingEnergy == true)
            GetCurrentCloudsLevel();
        if (sunBaseInstance)
            GetCurrentCloudsLevel();

        if (angle >= -margin)
        {
            if (angle < -2.0f)
            {
                currentFactors->atmosphereSunReflections = TimeFraction(margin, 2.0f, -angle);
                currentFactors->sunPower = 0.0f;
            }
            else
            {
                if (angle <= 2.0f)
                {
                    float offset = CenteredFraction(-2.0f, 2.0f, angle);
                    if (offset == 0.0f)
                    {
                        currentFactors->atmosphereSunReflections = 2.0f;
                        currentFactors->sunPower = 0.0f;
                    }
                    else
                    {
                        float distance = offset;
                        if (0.0f > offset)
                            distance = -offset;
                        currentFactors->atmosphereSunReflections = Lerp(1.0f, 2.0f, 1.0f - 2.0f * distance);
                        currentFactors->sunPower = 0.0f;
                    }
                }
                else
                {
                    currentFactors->atmosphereSunReflections = 1.0f;
                    float bounced = BouncedSunPower(angle);
                    float scale = currentFactors->sunOrbitDistance;
                    currentFactors->sunPower = bounced * scale * (scale * scale);
                }

                UWTACFactorsComponent* factors = currentFactors;

                float sunLight = GetSunLigthPower() * factors->sunPower;
                float light = factors->atmosphereSunReflections * 200.0f + sunLight;
                factors->brightnessLevel = Lerp(0.0f, 1.0f, TimeFraction(0.0f, 100000.0f, light));
            }
        }
        else
        {
            currentFactors->atmosphereSunReflections = 0.0f;
            currentFactors->brightnessLevel = 0.0f;
            currentFactors->sunVisibility = false;
            currentFactors->sunPower = 0.0f;
        }
    }
}
