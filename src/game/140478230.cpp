// address: 0x140478230
// name: ATS_Manager::GetEntrenceInnerIndexByActor
// uses: FNameToString = 0x1405cb260
// uses: StringIntMapFindId = 0x14029ed40
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"

struct FSetElementId
{
    int32 Index;
};

struct FStringIntMapElement
{
    FString Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
    int32 Pad;
};

void FNameToString(const FName* name, FString* outString);
FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString* key);
void FMemoryFree(void* ptr);

int32 ATS_Manager::GetEntrenceInnerIndexByActor(class ATS_TunnelEntrence* const& entranceActor)
{
    FName name = entranceActor->namePrivate;
    FString nameStr;
    FNameToString(&name, &nameStr);
    FSetElementId id1;
    if (StringIntMapFindId(EntrancesIndex_raw, &id1, &nameStr)->Index == -1)
    {
        if (nameStr.Text.Data)
        {
            FMemoryFree(nameStr.Text.Data);
        }
        return -1;
    }
    FSetElementId id2;
    StringIntMapFindId(EntrancesIndex_raw, &id2, &nameStr);
    FStringIntMapElement* pair = (id2.Index != -1) ? &(*(FStringIntMapElement* const*)EntrancesIndex_raw)[id2.Index] : 0;
    int32 result = pair->Value;
    if (nameStr.Text.Data)
    {
        FMemoryFree(nameStr.Text.Data);
    }
    return result;
}
