// address: 0x14047d450
// name: ABU_UpgradeLineActor::IsAvailable
// uses: TMapFindId = 0x140475290
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_ManagerActor.h"

int32* TMapFindId(void* map, int32* outId, FString* key);

struct FLineNamePair {
    FString Key;
    ABU_UpgradeLineActor* Value;
    uint8 HashNext[0x8];
};

static inline FLineNamePair* FindLineEntry(uint8* map, FString* key)
{
    int32 id;
    TMapFindId(map, &id, key);
    if (id != -1)
    {
        FLineNamePair* data = *(FLineNamePair**)map;
        return &data[id];
    }
    return 0;
}

// Same body as ABU_ManagerActor::GetMainLineUpgradeLevel, which the game inlined here.
// NOTE: the game does not check FindLineEntry's result for null here.
static __forceinline int32 GetMainLineLevel(ABU_ManagerActor* manager)
{
    if (manager->ReadyToUse == true)
        return FindLineEntry(manager->LineNameIndex_raw, &manager->MainLineName)->Value->CurrentLevel;
    return -1;
}

bool ABU_UpgradeLineActor::IsAvailable()
{
    ABU_ManagerActor* manager = BuildingUpgradeManagerPtr;
    if (manager == nullptr || manager->ReadyToUse != true)
        return false;
    if (GetMainLineLevel(manager) >= MainLineLevelRequirement)
        return true;
    return false;
}
