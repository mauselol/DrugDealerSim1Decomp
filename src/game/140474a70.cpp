// address: 0x140474a70
// name: AWorldTimeAndConditions::EnableWeatherSystem
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void AWorldTimeAndConditions::EnableWeatherSystem()
{
    if (earlyWSCeremonyEnd == true)
        return;
    earlyNiceWeatherEnabled = false;
    earlyWSCeremonyEnd = false;
    int32 day = timeProfileInstance ? timeProfileInstance->iDay : 0;
    float hour = GetCurrentFloatHour();
    if (earlyWSEnabledDay == 0)
        earlyWSEnabledDay = day;
    if (earlyWSEnabledHour == 0.0f)
        earlyWSEnabledHour = hour;
}
