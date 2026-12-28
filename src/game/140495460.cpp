// address: 0x140495460
// name: Unknown_140495460
// Returns the quaternion (0, 0, sin, cos) of the yaw from one point to the other.
// uses: Unknown_1404ca920 = 0x1404ca920
#include "core.h"

// atan2 of the two differences, not inlined by the game.
float Unknown_1404ca920(float y, float x);

struct Unknown_140495460Quat
{
    float X, Y, Z, W;
};

// Unreal's FMath::SinCos.
static inline void SinCos(float* scalarSin, float* scalarCos, float value)
{
    float quotient = (0.31830988618f * 0.5f) * value;
    if (value >= 0.0f)
        quotient = (float)((int)(quotient + 0.5f));
    else
        quotient = (float)((int)(quotient - 0.5f));
    float y = value - (2.0f * 3.1415926535897932f) * quotient;

    float sign;
    if (y > 1.57079632679f)
    {
        y = 3.1415926535897932f - y;
        sign = -1.0f;
    }
    else if (y < -1.57079632679f)
    {
        y = -3.1415926535897932f - y;
        sign = -1.0f;
    }
    else
        sign = +1.0f;

    float y2 = y * y;
    *scalarSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
    float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
    *scalarCos = sign * p;
}

Unknown_140495460Quat Unknown_140495460(const FVector& from, const FVector& to)
{
    float dx = to.X - from.X;
    float dy = to.Y - from.Y;
    float angle = Unknown_1404ca920(dx, dy);
    float s, c;
    SinCos(&s, &c, angle * 0.5f);
    Unknown_140495460Quat result;
    result.X = 0.0f;
    result.Y = 0.0f;
    result.Z = -s;
    result.W = c;
    return result;
}
