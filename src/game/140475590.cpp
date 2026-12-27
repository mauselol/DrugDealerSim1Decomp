// address: 0x140475590
// name: AHumanoidActor::GetAddictionDataInFactor
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/AHumanoidActor.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline float InverseLerpClamped(float from, float to, float value)
{
    if (!(to >= from))
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

float AHumanoidActor::GetAddictionDataInFactor(int32 index, float value, float unused)
{
    AActiveSubstance* sub = SAEptr->GetSubstanceByIndex(index);
    float maxTime = !sub ? 100.0f : sub->fullAddictionAchiveIn;
    float alpha = InverseLerpClamped(0.0f, maxTime, value);
    return Lerp(0.0f, 1.0f, alpha);
}
