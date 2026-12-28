// address: 0x140476df0
// name: AWorldTimeAndConditions::GetCurrentCloudsSpeed
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

static inline float InverseLerpUnclamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - (value - to) / (from - to);
    return (value - from) / (to - from);
}

float AWorldTimeAndConditions::GetCurrentCloudsSpeed()
{
    float speed = InverseLerpUnclamped(0.0f, standardGametimeMultiplier, timeProfileInstance->iTimeMultiplier);
    return speed * standardCloudSpeed;
}
