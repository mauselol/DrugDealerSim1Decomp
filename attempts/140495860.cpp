// address: 0x140495860
// name: ASeasonProfile::Unknown_140495860
// attempt: 166 of 376 bytes right, 70 of 91 instructions match
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/ASeasonProfile.h"

float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool descending);

static inline float InlineLerp(float from, float to, float amount)
{
    if (!(amount > 0.0f))
        return from;
    if (amount >= 1.0f)
        return to;
    if (from == to)
        return from;
    if (!(to >= from))
        return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

static inline float InlineInverseLerp(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

static inline float SeasonAt(float x, float from, float to)
{
    if (x <= from)
        return 1.0f;
    return 1.0f - InlineInverseLerp(from, to, x);
}

void ASeasonProfile::Unknown_140495860()
{
    if (!unknown_670)
    {
        float length = seasonConditionsImpactance * 100.0f;
        seasonMargin = (100.0f - length) * 0.5f;
        for (int32 i = 0; i < 100; i++)
        {
            float x = (float)i;
            if (x >= seasonMargin)
            {
                unknown_4e0[i] = SeasonAt(x, seasonMargin + length, 100.0f);
            }
            unknown_350[i] = InlineLerp(0.0f, seasonConditionsImpactance, unknown_4e0[i]);
        }
        unknown_670 = true;
    }
}
