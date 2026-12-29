// address: 0x140478790
// name: ASeasonProfile_getAirProfile
// The native tables also use this implementation for ASubstancesAndEffects::GetHealthObject, AWorldTimeAndConditions::TimeProfile.
#include "core.h"

uint64 ASeasonProfile_getAirProfile(void* obj)
{
    return *(uint64*)((uint8*)obj + 0x330);
}
