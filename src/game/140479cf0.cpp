// address: 0x140479cf0
// name: ASeasonAstralProfile::GetSunsetTime
#include "types/ASeasonAstralProfile.h"

float ASeasonAstralProfile::GetSunsetTime()
{
    return sunHourCenter + sunHours * 0.5f;
}
