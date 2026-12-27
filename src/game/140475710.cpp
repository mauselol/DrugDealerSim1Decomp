// address: 0x140475710
// name: UHumanoidComponent::GetAddictionLevel
// uses: SubstanceFloatMapFindId = 0x140475180
#include "types/UHumanoidComponent.h"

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

float UHumanoidComponent::GetAddictionLevel(class AActiveSubstance* substance)
{
    if (!SubstanceFloatMapContains(addictionList_raw, substance))
    {
        return 0.0f;
    }
    return FindPairInSubstanceFloatMap(addictionList_raw, substance)->Value;
}
