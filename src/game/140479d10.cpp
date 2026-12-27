// address: 0x140479d10
// name: USeasonAstralComponent::GetSunsetTime
#include "types/USeasonAstralComponent.h"

float USeasonAstralComponent::GetSunsetTime()
{
    return sunHours * 0.5f + sunHourCenter;
}
