// address: 0x140479c50
// name: AWorldTimeAndConditions::GetSunPowerAfterBounced
// attempt: 11 of 82 bytes right, 4 of 20 instructions match
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetSunPowerAfterBounced(float angle)
{
    if (angle <= 0.0f)
        return 0.0f;
    if (angle < 1.0f / 0.016f)
        return angle * 0.016f + angle / 180.0f;
    if (angle < 90.0f)
        return 1.0f + angle / 180.0f;
    return 1.0f + 0.5f;
}
