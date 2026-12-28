// address: 0x14048e450
// name: UHumanoidComponent::SetToleranceLevel
// uses: SubstanceFloatMapEmplace = 0x14045bee0
// uses: SubstanceFloatMapFindId = 0x140475180
// uses: SubstanceFloatMapRemove = 0x140489f40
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

struct FSubstanceFloatInitializer
{
    AActiveSubstance* const& Key;
    const float& Value;
};

FSetElementId* SubstanceFloatMapFindId(const void* map, FSetElementId* outId, class AActiveSubstance* key);
FSetElementId* SubstanceFloatMapEmplace(void* map, FSetElementId* outId,
                                       const FSubstanceFloatInitializer& pair, bool* alreadyPresent);
int32 SubstanceFloatMapRemove(void* map, AActiveSubstance* key);

static inline bool SubstanceFloatMapContains(const void* map, AActiveSubstance* key)
{
    FSetElementId id;
    return SubstanceFloatMapFindId(map, &id, key)->Index != -1;
}

static inline FSubstanceFloatElement* FindPairInSubstanceFloatMap(const void* map, AActiveSubstance* key)
{
    FSetElementId id;
    SubstanceFloatMapFindId(map, &id, key);
    if (id.Index != -1)
        return &(*(FSubstanceFloatElement* const*)map)[id.Index];
    return nullptr;
}

void UHumanoidComponent::SetToleranceLevel(AActiveSubstance* substance, float level)
{
    AActiveSubstance* key = substance;
    float value = level;
    if (value != 0.0f)
    {
        if (!SubstanceFloatMapContains(toleranceList_raw, key))
        {
            FSetElementId id;
            SubstanceFloatMapEmplace(toleranceList_raw, &id, {substance, level}, nullptr);
        }
        else
            FindPairInSubstanceFloatMap(toleranceList_raw, key)->Value = value;
    }
    else if (SubstanceFloatMapContains(toleranceList_raw, key))
        SubstanceFloatMapRemove(toleranceList_raw, key);
}
