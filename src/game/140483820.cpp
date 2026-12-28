// address: 0x140483820
// name: LockpickRangeFactor
// The name is ours, from another solved file, not the game's.
// uses: InverseLerp = 0x140499230
#include "core.h"

float InverseLerp(float from, float to, float value, bool unbound);

static __forceinline float ClampedInverseLerp(float from, float to, float value)
{
    if (from > to)
    {
        return 1.0f - InverseLerp(to, from, value, false);
    }
    if (!(value > from))
    {
        return 0.0f;
    }
    if (value >= to)
    {
        return 1.0f;
    }
    return (value - from) / (to - from);
}

float LockpickRangeFactor(float low, float middle, float high, float value, float bonus)
{
    if (value == middle)
    {
        return 1.0f;
    }
    float factor;
    if (value <= middle)
    {
        factor = ClampedInverseLerp(low, middle, value);
    }
    else
    {
        factor = 1.0f - ClampedInverseLerp(middle, high, value);
    }
    if (bonus == 0.0f)
    {
        return factor;
    }
    float clamped = bonus < -0.75f ? -0.75f : bonus;
    clamped = clamped < 0.75f ? clamped : 0.75f;
    return (clamped + 1.0f) * factor;
}
