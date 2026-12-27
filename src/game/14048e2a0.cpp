// address: 0x14048e2a0
// name: UWTACFactorsComponent::SetRainState
#include "types/UWTACFactorsComponent.h"

void UWTACFactorsComponent::SetRainState(bool state)
{
    isRaining = state;
    if (!state)
        rainValue = 0.0f;
    else
        rainValue = 0.01f;
}
