// address: 0x140479d40
// name: AHumanoidActor::GetToleranceDataFactor
// attempt: 239 of 245 bytes right, 53 of 59 instructions match
// uses: UAddictionComp::GetDataLevel = 0x140477b60
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
#include "types/AHumanoidActor.h"
#include "types/UAddictionComp.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float a, float b, float alpha);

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

static inline float FullTolerance(ASubstancesAndEffects* effects, int32 index)
{
    AActiveSubstance* substance = effects->GetSubstanceByIndex(index);
    return !substance ? 100.0f : substance->fullToleranceAchiveIn;
}

static inline float MaxToleranceFactor(ASubstancesAndEffects* effects, int32 index)
{
    AActiveSubstance* substance = effects->GetSubstanceByIndex(index);
    return !substance ? 0.7f : substance->maxToleranceFactor;
}

float AHumanoidActor::GetToleranceDataFactor(int32 index, float time)
{
    ASubstancesAndEffects* effects = SAEptr;
    float level = ToleranceData->GetDataLevel(index, time);
    float fullTolerance = FullTolerance(effects, index);
    float maxFactor = MaxToleranceFactor(effects, index);
    return Lerp(0.0f, maxFactor, InverseLerpClamped(0.0f, fullTolerance, level));
}
