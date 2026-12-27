// address: 0x140478af0
// name: ABU_ManagerActor::GetMainLineUpgradeLevel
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

int32 ABU_ManagerActor::GetMainLineUpgradeLevel()
{
    if (ReadyToUse == true)
    {
        return FindLineEntry(LineNameIndex_raw, &MainLineName)->Value->CurrentLevel;
    }
    return -1;
}
