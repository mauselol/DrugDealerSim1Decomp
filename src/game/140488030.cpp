// address: 0x140488030
// name: AWorldTimeAndConditions::RecoverDataSnapshot
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
// uses: UCepWeatherComponent::RecoverDataSnapshot = 0x140488300
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include "types/UWTACFactorsComponent.h"

void TArrayFloatResizeGrow(void* arr, int32 prevNum);

static inline void AddFloat(TArray<float>* arr, float value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        TArrayFloatResizeGrow(arr, index);
    arr->Data[index] = value;
}

static inline int32 PadFloats(UWTACFactorsComponent* f)
{
    int32 oldNum = f->factorFloats.Num;
    if (oldNum < f->targetFloatsCount)
    {
        int32 i = oldNum;
        do
        {
            AddFloat(&f->factorFloats, 0.0f);
            ++i;
        } while (i < f->targetFloatsCount);
    }
    return oldNum;
}

static inline bool IsOne(float value)
{
    if (value == 1.0f)
        return true;
    return false;
}

static inline void RecoverFactors(UWTACFactorsComponent* f)
{
    f->rainValue = f->factorFloats.Data[100];
    f->cloudsLevel = f->factorFloats.Data[101];
    f->sunRaysAngle = f->factorFloats.Data[102];
    f->isRaining = IsOne(f->factorFloats.Data[103]);
    f->fogState = IsOne(f->factorFloats.Data[104]);
    f->fogLevel = f->factorFloats.Data[105];
    f->sunVisibility = IsOne(f->factorFloats.Data[106]);
    *(bool*)&f->unknown_16d[0] = IsOne(f->factorFloats.Data[107]);
    f->sunOrbit = f->factorFloats.Data[110];
    f->sunOrbitAngle = f->factorFloats.Data[111];
    f->sunOrbitDistance = f->factorFloats.Data[112];
    f->sunLumens = f->factorFloats.Data[113];
    f->brightnessLevel = f->factorFloats.Data[114];
    f->moonOrbit = f->factorFloats.Data[115];
    f->moonOrbitAngle = f->factorFloats.Data[116];
    f->orbitPhase = f->factorFloats.Data[117];
    f->atmosphereSunReflections = f->factorFloats.Data[118];
    f->sunPower = f->factorFloats.Data[119];
    f->starsIntensity = f->factorFloats.Data[120];
}

void AWorldTimeAndConditions::RecoverDataSnapshot(bool nativeRecover)
{
    if (currentFactors)
    {
        UWTACFactorsComponent* factors = currentFactors;
        int32 oldNum = PadFloats(factors);
        if (oldNum != 0)
        {
            float day = currentFactors->factorFloats.Data[50];
            float hour = currentFactors->factorFloats.Data[51];
            float minute = currentFactors->factorFloats.Data[52];
            earlyNiceWeatherEnabled = IsOne(currentFactors->factorFloats.Data[53]);
            earlyWSCeremonyEnd = IsOne(currentFactors->factorFloats.Data[54]);
            earlyWSEnabledDay = (int32)currentFactors->factorFloats.Data[55];
            earlyWSEnabledHour = currentFactors->factorFloats.Data[56];
            int32 iDay = (int32)day;
            int32 iHour = (int32)hour;
            int32 iMinute = (int32)minute;
            if (nativeRecover == true && iDay + iHour + iMinute > 0)
            {
                ATimeProfile* time = timeProfileInstance;
                time->iDay = iDay;
                time->iHour = iHour;
                time->iMinute = iMinute;
                time->iSec = 0.0f;
                time->NormalizeTime();
            }
            RecoverFactors(currentFactors);
            if (!weatherProfileInstance->rootHandler)
                weatherProfileInstance->rootHandler = this;
            weatherProfileInstance->RecoverDataSnapshot();
        }
    }
}
