// address: 0x140479cb0
// name: ASeasonAstralProfile::GetSunriseTime
#include "types/ASeasonAstralProfile.h"

float ASeasonAstralProfile::GetSunriseTime()
{
    return sunHourCenter - sunHours * 0.5f;
}
