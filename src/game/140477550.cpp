// address: 0x140477550
// name: AWorldTimeAndConditions::GetCurrentNigthBrightness
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: InverseLerp = 0x140499230
// uses: Unknown_141e3e440 = 0x141e3e440
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

float Unknown_141e3e440(float a, float b);
float InverseLerp(float from, float to, float value, bool unbound);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

float AWorldTimeAndConditions::GetCurrentNigthBrightness()
{
    float day = timeProfileInstance ? timeProfileInstance->dayFloatResult() : 0.0f;
    float halfPhase = moonPhaseLength * 0.5f;
    float offset = Unknown_141e3e440(day, moonPhaseLength) - halfPhase;
    if (offset < 0.0f)
        offset *= -1.0f;
    moonPhaseMidpointDistance = offset;
    float factor = InverseLerpClamped(0.0f, halfPhase, moonPhaseMidpointDistance);
    float extra = !(factor > 0.0f) ? 0.0f : factor >= 1.0f ? 0.3f : factor * 0.3f;
    return 0.3f + extra;
}
