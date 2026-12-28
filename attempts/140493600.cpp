// address: 0x140493600
// name: ABU_ManagerActor::UpgradeBought
// attempt: 79 of 180 bytes right, 36 of 50 instructions match
// uses: TMapFindId = 0x140475290
// uses: ABU_UpgradeLineActor::IsAvailable = 0x14047d450
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_ManagerActor.h"

int32* TMapFindId(void* map, int32* outId, FString* key);
void FMemoryFree(void* ptr);

struct FLineNamePair {
    FString Key;
    ABU_UpgradeLineActor* Value;
    uint8 HashNext[0x8];
};

static inline bool HasLine(uint8* map, FString* key)
{
    int32 id;
    return *TMapFindId(map, &id, key) != -1;
}

static inline FLineNamePair* FindLineEntry(uint8* map, FString* key)
{
    int32 id;
    TMapFindId(map, &id, key);
    if (id != -1)
        return *(FLineNamePair**)map + id;
    return 0;
}

// The game passes the name by value and frees it here.
bool ABU_ManagerActor::UpgradeBought(int32 level, FString* name)
{
    bool bought = false;
    if (HasLine(LineNameIndex_raw, name))
    {
        ABU_UpgradeLineActor* line = FindLineEntry(LineNameIndex_raw, name)->Value;
        if (line->IsAvailable() == true && line->CurrentLevel < line->MaxLevel)
        {
            line->CurrentLevel = level;
            bought = true;
            line->ProcessForLevel(level);
        }
    }
    if (name->Text.Data)
        FMemoryFree(name->Text.Data);
    return bought;
}
