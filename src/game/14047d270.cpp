// address: 0x14047d270
// name: AWorldTimeAndConditions::InnerDisableWeatherSystem
#include "types/AWorldTimeAndConditions.h"

void AWorldTimeAndConditions::InnerDisableWeatherSystem()
{
    earlyNiceWeatherEnabled = true;
    earlyWSCeremonyEnd = false;
    earlyWSEnabledDay = 0;
    earlyWSEnabledHour = 0.0f;
}
