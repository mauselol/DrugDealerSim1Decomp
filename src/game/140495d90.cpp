// address: 0x140495d90
// name: FrictionCurve
// uses: pow = 0x141e3e446
#include "core.h"

double pow(double x, double y);

float FrictionCurve(float factor, int32 order)
{
    if (factor > 0.0f)
    {
        if (factor >= 1.0f)
            return 1.0f;

        return (float)(pow((double)factor, 1.0 + (double)(1 / order)) + factor * (1.0f - factor));
    }
    return 0.0f;
}
