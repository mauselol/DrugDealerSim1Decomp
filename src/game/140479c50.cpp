// address: 0x140479c50
// name: AWorldTimeAndConditions::GetSunPowerAfterBounced
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetSunPowerAfterBounced(float angle)
{
    float direct = 0.0f;
    float reflected = 0.0f;
    if (angle <= 0.0f)
    {
        reflected = 0.0f;
        direct = 0.0f;
    }
    else
    {
        if (angle >= 1.0f / 0.016f)
            direct = 1.0f;
        else
            direct = angle * 0.016f;
        if (angle >= 90.0f)
            reflected = 0.5f;
        else
            reflected = angle * (1.0f / 180.0f);
    }
    return direct + reflected;
}
