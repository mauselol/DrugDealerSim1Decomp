// address: 0x1404956f0
// name: ATrainControllerCode::calcTotalFrictionForce
// uses: FrictionCurve = 0x140495d90
#include "types/ATrainControllerCode.h"

float FrictionCurve(float factor, int32 order);

float ATrainControllerCode::calcTotalFrictionForce()
{
    float factor = 0.0f;
    if (slopeAngle > 0.0f)
    {
        if (slopeAngle >= 1.04719758f)
        {
            factor = 1.0f;
        }
        else
        {
            factor = slopeAngle * 0.95492965f;
        }
    }
    if (factor > 0.01f)
    {
        factor = FrictionCurve(factor, 3);
    }
    return factor < 0.9f ? factor : 0.9f;
}
