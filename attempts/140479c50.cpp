// address: 0x140479c50
// name: AWorldTimeAndConditions::GetSunPowerAfterBounced
// attempt: 13 of 82 bytes right, 3 of 20 instructions match
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetSunPowerAfterBounced(float angle)
{
    if (angle <= 0.0f)
        return 0.0f;
    if (angle > 90.0f)
        angle = 90.0f;
    float base = angle * 0.016f;
    if (base > 1.0f)
        base = 1.0f;
    return base + angle * (1.0f / 180.0f);
}
