// address: 0x140495e80
// name: Lerp
// The name is ours, from another solved file, not the game's.
#include "core.h"

float Lerp(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from == to) return from;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}
