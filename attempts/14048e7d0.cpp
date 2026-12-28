// address: 0x14048e7d0
// name: UCepWeatherComponent::Unknown_14048e7d0
// attempt: 135 of 2221 bytes right, 178 of 490 instructions match
// uses: __imp_rand = 0x141ea38b0
// uses: AWorldTimeAndConditions::GetAnyTimeSunPower = 0x140475930
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UCepWeatherComponent.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"

extern "C" __declspec(dllimport) int32 rand();

static inline float RandRange(float a, float b)
{
    return a + (float)rand() * (1.0f / 32767.0f) * (b - a);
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
        hi += minBound - lo;
        lo = minBound;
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

static inline float EaseOutQuad(float t)
{
    if (t <= 0.0f)
        return 0.0f;
    if (t >= 1.0f)
        return 1.0f;
    return t * (1.0f - t + 1.0f);
}

void UCepWeatherComponent::Unknown_14048e7d0(int32 day)
{
    seasonRainSet.Data[day] = true;

    float dA = seasonRainDensityA.Data[day];
    float dB = seasonRainDensityB.Data[day];
    float diff = dA - dB;
    if (diff < 0.0f)
    {
        diff = -diff;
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
        dA -= over;
        dB = 1.0f;
    }

    float density = RandRange(dA, dB);
    float rainLenFrac = (density + seasonCalcRainChance.Data[day]) * 0.5f;
    float rainHours = rainLenFrac * 24.0f;
    float cBase = density * 1.5f;
    float startHour = RandRange(0.0f, 24.0f - rainHours);
    float endHour = startHour + rainHours;

    seasonRainStartHour.Data[day] = startHour;
    seasonRainEndHour.Data[day] = endHour;
    seasonRainDensity.Data[day] = density;

    UDayConditionsLogger_UE* clouds = rootHandler->seasonClouds.Data[day];
    UDayConditionsLogger_UE* rain = rootHandler->seasonRainDetails.Data[day];
    UDayConditionsLogger_UE* heat = rootHandler->seasonHeatProfile.Data[day];

    int32 startIdx = HourToIndex(clouds, startHour);
    int32 endIdx = HourToIndex(clouds, endHour);

    clouds->commitingMode = true;
    clouds->lastWriteIndex = -1;
    clouds->firstCommitIndex = -1;

    rain->commitingMode = true;
    rain->lastWriteIndex = -1;
    rain->firstCommitIndex = -1;

    heat->commitingMode = true;
    heat->lastWriteIndex = -1;
    heat->firstCommitIndex = -1;

    int32 step = clouds->commitJumps;
    if (step > endIdx - startIdx)
        step = 1;

    float heatAccum = 0.0f;
    float sunSum = 0.0f;
    float sunCount = 0.0f;
    for (float h = startHour - 16.0f; h < startHour; h += 1.0f)
    {
        int32 d = day;
        float wrappedH = h;
        while (wrappedH < 0.0f)
        {
            wrappedH += 24.0f;
            d--;
        }
        while (d < 0)
            d += yearDaysLen;
        sunSum += rootHandler->GetAnyTimeSunPower(d, wrappedH);
        sunCount += 1.0f;
    }
    float avgSun = sunSum / sunCount;

    float lastHeatVal = 0.0f;
    for (int32 idx = startIdx; idx <= endIdx; idx += step)
    {
        float cMax = cBase + 1.5f;
        float cMin = cBase + 0.5f;
        ClampRange(cMin, cMax, 1.25f, 2.5f);
        float cVal = RandRange(cMin, cMax);

        float rMin = rainLenFrac - 0.3f;
        float rMax = rainLenFrac + 0.3f;
        ClampRange(rMin, rMax, 0.2f, 1.0f);
        float hMin = avgSun - 0.2f;
        float rVal = RandRange(rMin, rMax);

        float hMax = avgSun + 0.2f;
        ClampRange(hMin, hMax, 0.1f, 0.5f);
        lastHeatVal = RandRange(hMin, hMax);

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
    float h = endHour;
    while (remaining > 0.0f)
    {
        offset += step;
        h += (float)offset * heat->markupMinuteStep;
        while (h >= 24.0f)
        {
            h -= 24.0f;
            curDay++;
        }
        while (curDay >= yearDaysLen)
            curDay -= yearDaysLen;
        if (curDay != prevDay)
        {
            curHeat->commitingMode = false;
            curHeat->lastWriteIndex = -1;
            curHeat->firstCommitIndex = -1;
            if (day == prevDay)
                crossedDay = true;
            curHeat = rootHandler->seasonHeatProfile.Data[curDay];
            if (lastHeatVal >= 0.0f)
                curHeat->startCommitVal = 0.0f;
            curHeat->commitingMode = true;
            curHeat->lastWriteIndex = -1;
            curHeat->firstCommitIndex = -1;
            prevDay = curDay;
        }
        float sunPow = rootHandler->GetAnyTimeSunPower(curDay, h);
        remaining = (float)((double)(remaining - sunPow * 0.5f) - 0.03);
        curHeat->SetValueByIndex(HourToIndex(curHeat, h), EaseOutQuad(sunPow));
    }

    clouds->commitingMode = false;
    clouds->lastWriteIndex = -1;
    clouds->firstCommitIndex = -1;
    if (startIdx > 0)
    {
        int32 i = (int32)startHour;
        int32 j = (int32)(startHour - 1.0f);
        clouds->vals.Data[j] = (clouds->vals.Data[i] + clouds->vals.Data[j]) * 0.5f;
        clouds->curWriteIndex = j;
    }

    rain->commitingMode = false;
    rain->lastWriteIndex = -1;
    rain->firstCommitIndex = -1;

    if (!crossedDay)
    {
        heat->commitingMode = false;
        heat->lastWriteIndex = -1;
        heat->firstCommitIndex = -1;
    }
    if (curHeat->commitingMode == 1)
    {
        curHeat->commitingMode = false;
        curHeat->lastWriteIndex = -1;
        curHeat->firstCommitIndex = -1;
    }

    float fogScore = rainHours * density * 2.0f;
    int32 nextDay = day + 1;
    while (nextDay >= yearDaysLen)
        nextDay -= yearDaysLen;
    float nextSunrise = sunDataSunrises.Data[nextDay];
    float threshold = nextSunrise + 24.0f - seasonRainEndHour.Data[day];
    if (fogScore > threshold)
    {
        float fogDensity = EaseOutQuad((fogScore - threshold) / (48.0f - (nextSunrise + nextSunrise)));
        seasonFogSet.Data[nextDay] = true;
        seasonFogDensity.Data[nextDay] = fogDensity;
    }
}
