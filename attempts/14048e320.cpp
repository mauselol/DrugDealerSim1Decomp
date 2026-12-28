// address: 0x14048e320
// name: UWTACFactorsComponent::SetSunOrbitProgress
// attempt: 50 of 77 bytes right, 9 of 18 instructions match
#include "types/UWTACFactorsComponent.h"

void UWTACFactorsComponent::SetSunOrbitProgress(float progress)
{
    if (progress <= 0.0f || progress >= 360.0f)
    {
        sunOrbit = progress <= 0.0f ? -1.0f : 1.0f;
        return;
    }
    progress /= 360.0f;
    if (progress <= 0.0f || progress >= 1.0f)
    {
        sunOrbit = progress <= 0.0f ? -1.0f : 1.0f;
        return;
    }
    sunOrbit = progress * 2.0f - 1.0f;
}
