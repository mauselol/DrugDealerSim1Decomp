// address: 0x140479d40
// name: AHumanoidActor::GetToleranceDataFactor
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

// The game's codegen keeps the effects pointer in a single-member wrapper. This
// shape reproduces the target's register allocation for the substance lookups.
struct EffectsRef
{
    ASubstancesAndEffects* Ptr;
};

static inline float ClampTolerance(float full, float level)
{
    if (!(full >= 0.0f))
        return 1.0f - InverseLerp(full, 0.0f, level, false);
    if (!(level > 0.0f))
        return 0.0f;
    if (level >= full)
        return 1.0f;
    return level / full;
}

float AHumanoidActor::GetToleranceDataFactor(int32 index, float time)
{
    EffectsRef effects;
    effects.Ptr = SAEptr;
    float level = ToleranceData->GetDataLevel(index, time);
    AActiveSubstance* substance = effects.Ptr->GetSubstanceByIndex(index);
    float fullTolerance = !substance ? 100.0f : substance->fullToleranceAchiveIn;
    substance = effects.Ptr->GetSubstanceByIndex(index);
    float maxFactor = !substance ? 0.7f : substance->maxToleranceFactor;
    return Lerp(0.0f, maxFactor, ClampTolerance(fullTolerance, level));
}
