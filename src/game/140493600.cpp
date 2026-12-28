// address: 0x140493600
// name: ABU_ManagerActor::UpgradeBought
// uses: TMapFindId = 0x140475290
// uses: ABU_UpgradeLineActor::IsAvailable = 0x14047d450
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_ManagerActor.h"

int32* TMapFindId(void* map, int32* outId, FString* key);
void FMemoryFree(void* ptr);

struct FSetElementId {
    int32 Index;
};

struct FLineNamePair {
    FString Key;
    ABU_UpgradeLineActor* Value;
    uint8 HashNext[0x8];
};

static inline bool HasLine(uint8* map, FString* key)
{
    FSetElementId id;
    return *TMapFindId(map, &id.Index, key) != -1;
}

static inline FLineNamePair* FindLineEntry(uint8* map, FString* key)
{
    FSetElementId id;
    TMapFindId(map, &id.Index, key);
    TArray<FLineNamePair>& elements = *reinterpret_cast<TArray<FLineNamePair>*>(map);
    if (id.Index != -1)
        return &elements.Data[id.Index];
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
