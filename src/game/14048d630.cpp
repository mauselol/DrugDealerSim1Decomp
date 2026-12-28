// address: 0x14048d630
// name: AWorldTimeAndConditions::SaveDataSnapshot
// uses: UCepWeatherComponent::SaveDataSnapshot = 0x14048d900
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UWTACFactorsComponent.h"

static inline void SaveFactors(UWTACFactorsComponent* f)
{
    f->factorFloats.Data[100] = f->rainValue;
    f->factorFloats.Data[101] = f->cloudsLevel;
    f->factorFloats.Data[102] = f->sunRaysAngle;
    if (f->isRaining == true) f->factorFloats.Data[103] = 1.0f;
    else f->factorFloats.Data[103] = 0.0f;
    if (f->fogState == true) f->factorFloats.Data[104] = 1.0f;
    else f->factorFloats.Data[104] = 0.0f;
    f->factorFloats.Data[105] = f->fogLevel;
    if (f->sunVisibility == true) f->factorFloats.Data[106] = 1.0f;
    else f->factorFloats.Data[106] = 0.0f;
    if (*(bool*)&f->unknown_16d[0] == true) f->factorFloats.Data[107] = 1.0f;
    else f->factorFloats.Data[107] = 0.0f;
    f->factorFloats.Data[110] = f->sunOrbit;
    f->factorFloats.Data[111] = f->sunOrbitAngle;
    f->factorFloats.Data[112] = f->sunOrbitDistance;
    f->factorFloats.Data[113] = f->sunLumens;
    f->factorFloats.Data[114] = f->brightnessLevel;
    f->factorFloats.Data[115] = f->moonOrbit;
    f->factorFloats.Data[116] = f->moonOrbitAngle;
    f->factorFloats.Data[117] = f->orbitPhase;
    f->factorFloats.Data[118] = f->atmosphereSunReflections;
    f->factorFloats.Data[119] = f->sunPower;
    f->factorFloats.Data[120] = f->starsIntensity;
}

void AWorldTimeAndConditions::SaveDataSnapshot()
{
    float day = (float)timeProfileInstance->iDay;
    float hour = (float)timeProfileInstance->iHour;
    debSaveMinute = (float)timeProfileInstance->iMinute;
    currentFactors->factorFloats.Data[50] = day;
    currentFactors->factorFloats.Data[51] = hour;
    currentFactors->factorFloats.Data[52] = debSaveMinute;
    if (earlyNiceWeatherEnabled == true) currentFactors->factorFloats.Data[53] = 1.0f;
    else currentFactors->factorFloats.Data[53] = 0.0f;
    if (earlyWSCeremonyEnd == true) currentFactors->factorFloats.Data[54] = 1.0f;
    else currentFactors->factorFloats.Data[54] = 0.0f;
    currentFactors->factorFloats.Data[55] = (float)earlyWSEnabledDay;
    currentFactors->factorFloats.Data[56] = earlyWSEnabledHour;
    SaveFactors(currentFactors);
    weatherProfileInstance->SaveDataSnapshot();
}
