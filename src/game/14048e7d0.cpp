// address: 0x14048e7d0
// name: UCepWeatherComponent::Unknown_14048e7d0
// uses: __imp_rand = 0x141ea38b0
// uses: AWorldTimeAndConditions::GetAnyTimeSunPower = 0x140475930
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"

extern "C" __declspec(dllimport) int32 rand();

static inline float FRand()
{
    return (float)rand() * (1.0f / 32767.0f);
}

static inline float RandRange(float a, float b)
{
    return a + (b - a) * FRand();
}

static inline int32 HourToIndex(UDayConditionsLogger_UE* logger, float hour)
{
    int32 h = 0;
    while (hour > 1.0f)
    {
        hour -= 1.0f;
        h++;
    }
    int32 m = 0;
    float step = logger->markupHourStep;
    while (hour > step)
    {
        hour -= step;
        m++;
    }
    return h * logger->markupsPerHour + m;
}

static inline void ClampRange(float& lo, float& hi, float minBound, float maxBound)
{
    if (lo < minBound)
    {
        float missing = minBound - lo;
        lo = minBound;
        hi += missing;
        if (hi > maxBound)
            hi = maxBound;
    }
    if (hi > maxBound)
    {
        lo -= hi - maxBound;
        if (lo < minBound)
            lo = minBound;
    }
}

static inline void StartSession(UDayConditionsLogger_UE* logger, float startValue)
{
    if (startValue >= 0.0f)
        logger->startCommitVal = 0.0f;
    logger->commitingMode = true;
    logger->lastWriteIndex = -1;
    logger->firstCommitIndex = -1;
}

static inline void EndSession(UDayConditionsLogger_UE* logger)
{
    logger->commitingMode = false;
    logger->lastWriteIndex = -1;
    logger->firstCommitIndex = -1;
}

static inline float RandAround(float middle, float spread, float minBound, float maxBound)
{
    float lo = middle - spread;
    float hi = middle + spread;
    ClampRange(lo, hi, minBound, maxBound);
    return RandRange(lo, hi);
}

static inline void KeepInYear(int32& day, int32 daysLen)
{
    while (day >= daysLen)
        day -= daysLen;
}

static inline float EaseOutQuad(float t)
{
    if (t <= 0.0f)
        t = 0.0f;
    else if (t >= 1.0f)
        t = 1.0f;
    else
        t *= 1.0f - t + 1.0f;
    return t;
}

void UCepWeatherComponent::Unknown_14048e7d0(int32 day)
{
    seasonRainSet.Data[day] = true;

    float dA = seasonRainDensityA.Data[day];
    float dB = seasonRainDensityB.Data[day];
    float diff = dA - dB;
    if (diff < 0.0f)
    {
        diff *= -1.0f;
        float tmp = dB;
        dB = dA;
        dA = tmp;
    }

    if ((double)diff < 0.3)
    {
        // NOTE: the game adds dA + 0.3f to dB instead of assigning dA + 0.3f.
        dB += dA + 0.3f;
    }
    if (dB > 1.0f)
    {
        float over = dB - 1.0f;
        dB = 1.0f;
        dA -= over;
    }

    float density = RandRange(dA, dB);
    float rainLenFrac = (density + seasonCalcRainChance.Data[day]) * 0.5f;
    float rainHours = rainLenFrac * 24.0f;
    float startHour = RandRange(0.0f, 24.0f - rainHours);
    float cBase = density * 1.5f;

    seasonRainStartHour.Data[day] = startHour;
    seasonRainEndHour.Data[day] = startHour + rainHours;
    seasonRainDensity.Data[day] = density;

    UDayConditionsLogger_UE* clouds = rootHandler->seasonClouds.Data[day];
    UDayConditionsLogger_UE* rain = rootHandler->seasonRainDetails.Data[day];
    UDayConditionsLogger_UE* heat = rootHandler->seasonHeatProfile.Data[day];

    int32 startIdx = HourToIndex(clouds, startHour);
    int32 endIdx = HourToIndex(clouds, startHour + rainHours);

    StartSession(clouds, -1.0f);
    StartSession(rain, -1.0f);
    StartSession(heat, -1.0f);

    int32 step = clouds->commitJumps;
    if (step > endIdx - startIdx)
        step = 1;

    float heatAccum = 0.0f;
    float sunSum = 0.0f;
    float sunCount = 0.0f;
    for (float h = startHour - 16.0f; h < startHour; h += 1.0f)
    {
        int32 rainDay = day;
        float wrappedH = h;
        while (wrappedH < 0.0f)
        {
            wrappedH += 24.0f;
            day--;
        }
        while (day < 0)
            day += yearDaysLen;
        sunSum += rootHandler->GetAnyTimeSunPower(day, wrappedH);
        sunCount += 1.0f;
        day = rainDay;
    }

    float lastHeatVal = 0.0f;
    for (int32 idx = startIdx; idx <= endIdx; idx += step)
    {
        float cVal = RandAround(cBase + 1.0f, 0.5f, 1.25f, 2.5f);
        float rVal = RandAround(rainLenFrac, 0.3f, 0.2f, 1.0f);
        float avgSun = sunSum / sunCount;
        lastHeatVal = RandAround(avgSun, 0.2f, 0.1f, 0.5f);

        clouds->SetValueByIndex(idx, cVal);
        rain->SetValueByIndex(idx, rVal);
        heat->SetValueByIndex(idx, lastHeatVal);

        heatAccum += rVal;
    }

    float remaining = heatAccum > 10.0f ? 10.0f : heatAccum;
    int32 offset = 0;
    int32 curDay = day;
    int32 prevDay = day;
    bool crossedDay = false;
    UDayConditionsLogger_UE* curHeat = heat;
    float h = startHour + rainHours;
    while (remaining > 0.0f)
    {
        offset += step;
        h += (float)offset * heat->markupMinuteStep;
        while (h >= 24.0f)
        {
            h -= 24.0f;
            curDay++;
        }
        KeepInYear(curDay, yearDaysLen);
        if (curDay != prevDay)
        {
            EndSession(curHeat);
            if (day == prevDay)
                crossedDay = true;
            curHeat = rootHandler->seasonHeatProfile.Data[curDay];
            StartSession(curHeat, lastHeatVal);
            prevDay = curDay;
        }
        float sunPow = rootHandler->GetAnyTimeSunPower(curDay, h);
        remaining = (float)((double)(remaining - sunPow * 0.5f) - 0.03);
        curHeat->SetValueByIndex(HourToIndex(curHeat, h), EaseOutQuad(sunPow));
    }

    EndSession(clouds);
    if (startIdx > 0)
    {
        int32 i = (int32)startHour;
        int32 j = (int32)(startHour - 1.0f);
        float value = (clouds->vals.Data[i] + clouds->vals.Data[j]) * 0.5f;
        clouds->curWriteIndex = j;
        clouds->vals.Data[j] = value;
    }

    EndSession(rain);

    if (!crossedDay)
    {
        EndSession(heat);
    }
    if (curHeat->commitingMode == 1)
    {
        EndSession(curHeat);
    }

    float fogScore = rainHours * density * 2.0f;
    int32 nextDay = day + 1;
    KeepInYear(nextDay, yearDaysLen);
    float nextSunrise = sunDataSunrises.Data[nextDay];
    float threshold = nextSunrise + 24.0f - seasonRainEndHour.Data[day];
    if (fogScore > threshold)
    {
        fogScore = (fogScore - threshold) / (48.0f - (nextSunrise + nextSunrise));
        fogScore = EaseOutQuad(fogScore);
        seasonFogSet.Data[nextDay] = true;
        seasonFogDensity.Data[nextDay] = fogScore;
    }
}
