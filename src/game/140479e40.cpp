// address: 0x140479e40
// name: AHumanoidActor::GetToleranceDataInFactor
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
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

float AHumanoidActor::GetToleranceDataInFactor(int32 index, float value, float unused)
{
    ASubstancesAndEffects* substances = SAEptr;
    AActiveSubstance* sub = substances->GetSubstanceByIndex(index);
    float fullTolerance = !sub ? 100.0f : sub->fullToleranceAchiveIn;
    sub = substances->GetSubstanceByIndex(index);
    float maxFactor = !sub ? 0.7f : sub->maxToleranceFactor;
    float alpha = InverseLerpClamped(0.0f, fullTolerance, value);
    return Lerp(0.0f, maxFactor, alpha);
}
