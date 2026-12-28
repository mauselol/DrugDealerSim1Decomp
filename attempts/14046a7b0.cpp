// address: 0x14046a7b0
// name: AWorldTimeAndConditions::Calc
// attempt: 585 of 3116 bytes right, 239 of 657 instructions match
// uses: AWorldTimeAndConditions::CalcInteraction = 0x14046cfd0
// uses: AWorldTimeAndConditions::CalcSunPhysics = 0x14046d510
// uses: AWorldTimeAndConditions::CalcSunRaysAngle = 0x14046d8a0
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: UCepWeatherComponent::Unknown_140478580 = 0x140478580
// uses: UDayConditionsLogger_UE::GetValueByHour = 0x14047af70
// uses: UWTACFactorsComponent::SetSunOrbitProgress = 0x14048e320
// uses: UCepWeatherComponent::YearDay = 0x1404952b0
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
// uses: Unknown_141e3e440 = 0x141e3e440
#include "types/AWorldTimeAndConditions.h"
#include "types/ASeasonProfile.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/USeasonAstralComponent.h"
#include "types/UWTACFactorsComponent.h"

float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool descending);
float Unknown_141e3e440(float a, float b);

static __forceinline float InlineInverseLerp(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

static __forceinline float MapRangeClamped(float fromHour, float toHour, float fromVal, float toVal, float value)
{
    float span = toHour - fromHour;
    float t = InlineInverseLerp(0.0f, span, value - fromHour);
    return Lerp(0.0f, toVal - fromVal, t) + fromVal;
}

static __forceinline void UpdateCurrentDayData(AWorldTimeAndConditions* self, int32& day)
{
    if (self->timeProfileInstance)
        self->timeProfileInstance->dayFloatResult();
    UCepWeatherComponent* weather = self->weatherProfileInstance;
    day = weather->YearDay();
    self->currentImpactA = weather->impactA.Data[day];
    self->currentImpactB = weather->impactB.Data[day];
    int32 seasonIdxA = weather->seasonA.Data[day];
    self->currentSeasonA = seasonIdxA;
    int32 seasonIdxB = weather->seasonB.Data[day];
    self->currentSeasonB = seasonIdxB;
    if (seasonIdxA == 0)
    {
        self->tempAirProfileA = self->myBaseAirProfile;
    }
    else
    {
        ASeasonProfile* seasonA = weather->Seasons.Data[seasonIdxA - 1];
        self->tempSeasonProfileA = seasonA;
        self->tempAirProfileA = seasonA->airComp;
    }
    if (seasonIdxB == 0)
    {
        self->tempAirProfileB = self->myBaseAirProfile;
    }
    else
    {
        ASeasonProfile* seasonB = weather->Seasons.Data[seasonIdxB - 1];
        self->tempSeasonProfileB = seasonB;
        self->tempAirProfileB = seasonB->airComp;
    }
}

void AWorldTimeAndConditions::Calc()
{
    if (!calcRunning)
    {
        calcPhase = 0;
        calcRunning = true;
        return;
    }
    if (calcPhase == 0)
    {
        ++calcPhase;
        return;
    }
    if (calcPhase == 1)
    {
        if (disableSkyCalculations)
            return;

        int32 day;
        UpdateCurrentDayData(this, day);
        UCepWeatherComponent* weather = weatherProfileInstance;
        float margin = weather->enablingSunTimeMarginOnToggle;
        float degMargin = weather->sunCeremonyDegMargin;
        float sunrise = weather->sunDataSunrises.Data[day];
        float sunset = weather->sunDataSunsets.Data[day];
        float noon = weather->sunDataNoons.Data[day];
        float orbit = weather->sunOrbitData.Data[day];
        float orbitDist = weather->sunOrbitDistanceData.Data[day];
        float dawnStart = sunrise - (noon - sunrise) * margin;
        float duskEnd = (sunset - noon) * margin + sunset;
        float halfMargin = margin * 0.5f;
        float dawnEnd = (sunset - noon) * halfMargin + sunrise;
        float duskStart = sunset - (sunset - noon) * halfMargin;

        float hour = GetCurrentFloatHour();
        float stars;
        if (hour >= dawnEnd && hour <= duskStart)
        {
            stars = 0.0f;
        }
        else if (hour >= dawnStart && hour <= dawnEnd)
        {
            stars = 1.0f - InlineInverseLerp(0.0f, dawnEnd - dawnStart, hour - dawnStart);
        }
        else if (hour >= duskStart && hour <= duskEnd)
        {
            stars = InlineInverseLerp(0.0f, duskEnd - duskStart, hour - duskStart);
        }
        else if (hour >= duskEnd)
        {
            int32 nextDay = day + 1;
            int32 yearLen = weather->yearDaysLen;
            while (nextDay >= yearLen)
                nextDay -= yearLen;
            float nextSunrise = weather->Unknown_140478580(nextDay, 3, 0.0f);
            float nextNoon = weather->Unknown_140478580(nextDay, 5, 0.0f);
            float nextDawn = nextSunrise - (nextNoon - nextSunrise) * margin + 24.0f;
            float mid = (nextDawn - duskEnd) * 0.5f + duskEnd;
            if (hour == mid)
                stars = 3.0f;
            else if (hour < mid)
                stars = Lerp(3.0f, 1.0f, 1.0f - InlineInverseLerp(0.0f, mid - duskEnd, hour - duskEnd));
            else
                stars = Lerp(3.0f, 1.0f, InlineInverseLerp(0.0f, nextDawn - mid, hour - mid));
        }
        else
        {
            int32 prevDay = day - 1;
            while (prevDay < 0)
                prevDay += weather->yearDaysLen;
            float prevSunset = weather->Unknown_140478580(prevDay, 4, 0.0f);
            float prevNoon = weather->Unknown_140478580(prevDay, 5, 0.0f);
            float prevDusk = prevSunset - (prevSunset - prevNoon) * halfMargin;
            float mid = (dawnStart + 24.0f - prevDusk) * 0.5f + prevDusk;
            float shiftedHour = hour + 24.0f;
            if (shiftedHour < mid)
                stars = Lerp(3.0f, 1.0f, 1.0f - InlineInverseLerp(prevDusk, mid, shiftedHour));
            else if (shiftedHour == mid)
                stars = 3.0f;
            else
                stars = Lerp(3.0f, 1.0f, InlineInverseLerp(mid - 24.0f, dawnStart, hour));
        }
        currentFactors->starsIntensity = stars;

        bool skipOrbitLerp = false;
        if (hour >= dawnStart && hour <= duskEnd)
        {
            if (!currentFactors->sunVisibility)
                currentFactors->sunVisibility = true;
            if (hour != noon)
            {
                float fromHour, toHour, fromDeg, toDeg;
                if (hour < dawnEnd)
                {
                    fromHour = dawnStart;
                    toHour = dawnEnd;
                    fromDeg = 90.0f - degMargin;
                    toDeg = degMargin + 90.0f;
                }
                else
                {
                    if (hour < duskStart)
                    {
                        if (hour <= noon)
                        {
                            fromHour = dawnEnd;
                            toHour = noon;
                            fromDeg = degMargin + 90.0f;
                            toDeg = 180.0f;
                        }
                        else
                        {
                            fromHour = noon;
                            toHour = duskStart;
                            fromDeg = 180.0f;
                            toDeg = 270.0f - degMargin;
                        }
                    }
                    else
                    {
                        fromHour = duskStart;
                        toHour = duskEnd;
                        fromDeg = 270.0f - degMargin;
                        toDeg = degMargin + 270.0f;
                    }
                }
                currentFactors->SetSunOrbitProgress(MapRangeClamped(fromHour, toHour, fromDeg, toDeg, hour));
            }
            else
            {
                currentFactors->SetSunOrbitProgress(180.0f);
                currentFactors->sunOrbitAngle = orbit;
                currentFactors->sunOrbitDistance = orbitDist;
                currentFactors->orbitPhase = 1.0f;
                skipOrbitLerp = true;
            }
        }
        else
        {
            if (currentFactors->sunVisibility)
                currentFactors->sunVisibility = false;
            float fromHour, toHour, fromDeg, toDeg;
            if (hour < dawnStart)
            {
                fromHour = 0.0f;
                toHour = dawnStart;
                fromDeg = 0.0f;
                toDeg = 90.0f - degMargin;
            }
            else
            {
                fromHour = duskEnd;
                toHour = 24.0f;
                fromDeg = degMargin + 270.0f;
                toDeg = 360.0f;
            }
            currentFactors->SetSunOrbitProgress(MapRangeClamped(fromHour, toHour, fromDeg, toDeg, hour));
        }

        if (!skipOrbitLerp)
        {
            UCepWeatherComponent* w = weatherProfileInstance;
            float fromNoon, toNoon, fromAngle, toAngle, fromDist, toDist, elapsed;
            if (hour < noon)
            {
                if (day == 0)
                {
                    USeasonAstralComponent* base = w->baseAstralSettings;
                    fromNoon = base->sunHourCenter;
                    fromAngle = base->orbitToSurfaceAngle;
                    fromDist = base->baseDistance;
                }
                else
                {
                    fromNoon = w->sunDataNoons.Data[day - 1];
                    fromAngle = w->sunOrbitData.Data[day - 1];
                    fromDist = w->sunOrbitDistanceData.Data[day - 1];
                }
                toNoon = noon;
                toAngle = orbit;
                toDist = orbitDist;
                elapsed = 24.0f - fromNoon + hour;
            }
            else
            {
                uint32 target = (day == w->yearDaysLen - 1) ? 0 : day + 1;
                fromNoon = noon;
                toNoon = w->sunDataNoons.Data[target];
                fromAngle = orbit;
                toAngle = w->sunOrbitData.Data[target];
                fromDist = orbitDist;
                toDist = w->sunOrbitDistanceData.Data[target];
                elapsed = hour - noon;
            }
            float phase = InlineInverseLerp(0.0f, 24.0f - fromNoon + toNoon, elapsed);
            currentFactors->sunOrbitAngle = Lerp(fromAngle, toAngle, phase);
            currentFactors->sunOrbitDistance = Lerp(fromDist, toDist, phase);
            currentFactors->orbitPhase = phase;
        }

        timeProfileInstance->dayFloatResult();
        float curDay = timeProfileInstance ? timeProfileInstance->dayFloatResult() : 0.0f;
        currentFactors->moonOrbit = Unknown_141e3e440(Unknown_141e3e440(curDay, moonPhaseLength), 1.0f) * 2.0f - 1.0f;
        currentFactors->cloudsLevel = weatherProfileInstance->rootHandler->seasonClouds.Data[day]->GetValueByHour(hour, true);
        if (unknown_508 != day)
        {
            shadowCurveTimes[1] = sunrise;
            shadowCurveTimes[2] = noon;
            shadowCurveTimes[3] = sunset;
            unknown_508 = day;
        }
        unknown_48c += day;
        unknown_474 = 0;
        ++calcPhase;
        unknown_478 = 0;
        return;
    }
    if (calcPhase == 2)
    {
        if (disableWeatherSystem)
            return;
        int32 day;
        UpdateCurrentDayData(this, day);
        CalcSunRaysAngle();
        CalcSunPhysics();
        CalcInteraction();
        unknown_474 = 0;
        ++calcPhase;
        unknown_478 = 0;
        return;
    }
    if (calcPhase == 3)
    {
        unknown_474 = 0;
        unknown_478 = 0;
        calcPhase = 0;
        calcRunning = false;
    }
}
