// address: 0x140483920
// name: AWorldTimeAndConditions::PoliceArrestTimeShift
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
// uses: __imp_rand = 0x141ea38b0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

extern "C" __declspec(dllimport) int32 rand();

void AWorldTimeAndConditions::PoliceArrestTimeShift()
{
    float currentHour = GetCurrentFloatHour();
    int32 day = timeProfileInstance != nullptr ? timeProfileInstance->iDay : 0;
    ATimeProfile* timeProfile = timeProfileInstance;
    if (currentHour >= 18.0f)
    {
        day++;
        timeProfile->iDay = day;
        timeProfile->iHour = 9;
        timeProfile->iMinute = 20;
        timeProfile->iSec = 0.0f;
        timeProfile->NormalizeTime();
        return;
    }
    if (currentHour <= 7.35f)
    {
        timeProfile->iDay = day;
        timeProfile->iHour = 9;
        timeProfile->iMinute = 20;
        timeProfile->iSec = 0.0f;
        timeProfile->NormalizeTime();
        return;
    }
    float randomValue = (float)rand();
    // NOTE: the game tests randomValue * (0.8f / 32767.0f) > -2.0f, which is always true.
    if (randomValue * 2.44148068e-05f > -2.0f)
    {
        timeProfile = timeProfileInstance;
        timeProfile->iMinute += (int32)(randomValue * (48.0f / 32767.0f) + 120.0f);
        timeProfile->NormalizeTime();
    }
}
