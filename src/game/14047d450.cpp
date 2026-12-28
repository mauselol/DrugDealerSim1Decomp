// address: 0x14047d450
// name: ABU_UpgradeLineActor::IsAvailable
// uses: TMapFindId = 0x140475290
#include "types/ABU_ManagerActor.h"
#include "types/ABU_UpgradeLineActor.h"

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

bool ABU_UpgradeLineActor::IsAvailable()
{
    ABU_ManagerActor* manager = BuildingUpgradeManagerPtr;
    if (manager == 0 || manager->ReadyToUse != true)
        return false;
    int32 currentLevel = FindLineEntry(manager->LineNameIndex_raw, &manager->MainLineName)->Value->CurrentLevel;
    if (currentLevel < MainLineLevelRequirement)
        return false;
    return currentLevel >= MainLineLevelRequirement;
}
