// address: 0x14048e320
// name: UWTACFactorsComponent::SetSunOrbitProgress
#include "types/UWTACFactorsComponent.h"

void UWTACFactorsComponent::SetSunOrbitProgress(float progress)
{
    if (progress > 0.0f && progress < 360.0f)
    {
        progress /= 360.0f;
        if (progress > 0.0f && progress < 1.0f)
        {
            sunOrbit = progress * 2.0f - 1.0f;
            return;
        }
    }
    sunOrbit = progress <= 0.0f ? -1.0f : 1.0f;
}
