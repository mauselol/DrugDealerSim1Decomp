// address: 0x140479cd0
// name: USeasonAstralComponent::GetSunriseTime
#include "types/USeasonAstralComponent.h"

float USeasonAstralComponent::GetSunriseTime()
{
    return sunHourCenter - sunHours * 0.5f;
}
