// address: 0x140479f40
// name: UHumanoidComponent::GetToleranceFactor
// uses: SubstanceFloatMapFindId = 0x140475180
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UHumanoidComponent.h"
#include "types/AActiveSubstance.h"

struct FSetElementId
{
    int32 Index;
};

struct FSubstanceFloatElement
{
    class AActiveSubstance* Key;
    float Value;
    int32 HashNextId;
    int32 HashIndex;
};

FSetElementId* SubstanceFloatMapFindId(const void* map, FSetElementId* outId, class AActiveSubstance* key);
float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

static inline bool SubstanceFloatMapContains(const void* map, class AActiveSubstance* key)
{
    FSetElementId id;
    return SubstanceFloatMapFindId(map, &id, key)->Index != -1;
}

static inline FSubstanceFloatElement* FindPairInSubstanceFloatMap(const void* map, class AActiveSubstance* key)
{
    FSetElementId id;
    SubstanceFloatMapFindId(map, &id, key);
    if (id.Index != -1)
    {
        return &(*(FSubstanceFloatElement* const*)map)[id.Index];
    }
    return 0;
}

float UHumanoidComponent::GetToleranceFactor(class AActiveSubstance* substance)
{
    float value;
    if (!SubstanceFloatMapContains(toleranceList_raw, substance))
    {
        value = 0.0f;
    }
    else
    {
        value = FindPairInSubstanceFloatMap(toleranceList_raw, substance)->Value;
    }
    float alpha;
    if (substance->fullToleranceAchiveIn < 0.0f)
    {
        alpha = 1.0f - InverseLerp(substance->fullToleranceAchiveIn, 0.0f, value, false);
    }
    else if (value <= 0.0f)
    {
        alpha = 0.0f;
    }
    else if (value >= substance->fullToleranceAchiveIn)
    {
        alpha = 1.0f;
    }
    else
    {
        alpha = value / substance->fullToleranceAchiveIn;
    }
    return Lerp(0.0f, substance->maxToleranceFactor, alpha);
}
