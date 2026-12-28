// address: 0x140479b90
// name: UWTACFactorsComponent::GetSunOrbitAbsoluteDeg
#include "types/UWTACFactorsComponent.h"

float UWTACFactorsComponent::GetSunOrbitAbsoluteDeg()
{
    if (sunOrbit > -1.0f)
    {
        if (sunOrbit < 1.0f)
        {
            float progress = (sunOrbit - (-1.0f)) * 0.5f;
            if (progress > 0.0f)
            {
                if (progress < 1.0f)
                    return progress * 360.0f;
                return 360.0f;
            }
            return 0.0f;
        }
        return 360.0f;
    }
    return 0.0f;
}
