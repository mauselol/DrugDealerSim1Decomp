// address: 0x140484170
// name: ABU_ManagerActor::PrepareDataForUse
// uses: ABU_UpgradeLineActor::AdaptMaxLevel = 0x1404686e0
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
// uses: FNameToString = 0x1405cb260
// uses: TMapFindId = 0x140475290
// uses: Unknown_14045b460 = 0x14045b460
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_ManagerActor.h"
#include "types/ABU_UpgradeLineActor.h"

FString* FNameToString(const FName* name, FString* outString);
int32* TMapFindId(void* map, int32* outId, FString* key);
void FMemoryFree(void* ptr);

struct FLinePairInit
{
    FString* Key;
    ABU_UpgradeLineActor* const* Value;
};

void Unknown_14045b460(void* map, int32* outId, FLinePairInit* pair, bool* alreadyPresent);

struct FLineNamePair
{
    FString Key;
    ABU_UpgradeLineActor* Value;
    uint8 HashNext[0x8];
};

// The object name, at 0x18 of every UObject.
static inline FString* GetName(const ABU_UpgradeLineActor* line, FString* out, FName& name)
{
    name = *(const FName*)(line->unknown_000 + 0x18);
    return FNameToString(&name, out);
}

static inline void Free(FString& text)
{
    if (text.Text.Data)
        FMemoryFree(text.Text.Data);
}

static inline void Move(FString& out, FString& in)
{
    if (&out != &in)
    {
        Free(out);
        out.Text.Data = in.Text.Data;
        in.Text.Data = 0;
        auto& source = in.Text.Num;
        out.Text.Num = source;
        out.Text.Max = in.Text.Max;
        in.Text.Num = 0;
        in.Text.Max = 0;
    }
}

static inline int32 FindLine(void* map, const ABU_UpgradeLineActor* line, FString& name, FName& key)
{
    int32 id;
    int32 result = *TMapFindId(map, &id, GetName(line, &name, key));
    Free(name);
    return result;
}

static inline FLineNamePair* FindEntry(uint8* map, FString* key)
{
    int32 id;
    TMapFindId(map, &id, key);
    if (id != -1)
        return &(*(FLineNamePair**)map)[id];
    return 0;
}

static inline void SetMainLineName(ABU_ManagerActor* manager, const ABU_UpgradeLineActor* line, FName& key, FString& name)
{
    Move(manager->MainLineName, *GetName(line, &name, key));
    Free(name);
}

void ABU_ManagerActor::PrepareDataForUse()
{
    FName findKey, addKey, setKey, mainKey;
    HasMainLine = false;
    if (UpgradeLines.Num >= 1)
    {
        FString findName, addName, setName, mainName;
        for (ABU_UpgradeLineActor* const& line : UpgradeLines)
        {
            line->BuildingUpgradeManagerPtr = this;
            line->AdaptMaxLevel();

            if (FindLine(LineNameIndex_raw, line, findName, findKey) == -1)
            {
                FLinePairInit pair;
                pair.Key = GetName(line, &addName, addKey);
                pair.Value = &line;
                int32 id;
                Unknown_14045b460(LineNameIndex_raw, &id, &pair, 0);
                Free(addName);
            }
            else
            {
                FindEntry(LineNameIndex_raw, GetName(line, &setName, setKey))->Value = line;
                Free(setName);
            }

            ABU_UpgradeLineActor* current = line;
            if (current->MaxLevelAutoAdaptAfterLoad)
                current->AdaptMaxLevel();
            if (current->CurrentLevel >= 0)
                for (int32 level = 0; level <= current->CurrentLevel; ++level)
                    current->ProcessForLevel(level);

            if (line->IsMainUpgradeLine == true && !HasMainLine)
            {
                HasMainLine = true;
                SetMainLineName(this, line, mainKey, mainName);
            }
        }
    }

    if (HasMainLine == true)
    {
        ReadyToUse = true;
    }
    else if (UpgradeLines.Num == 1)
    {
        for (ABU_UpgradeLineActor* const& line : UpgradeLines)
        {
            line->IsMainUpgradeLine = true;
            HasMainLine = true;
            ReadyToUse = true;
            FName onlyKey;
            FString onlyName;
            SetMainLineName(this, line, onlyKey, onlyName);
        }
    }
    else
    {
        ReadyToUse = false;
    }
}
