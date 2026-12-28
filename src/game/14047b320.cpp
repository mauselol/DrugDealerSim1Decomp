// address: 0x14047b320
// name: ATS_Manager::HasEntrenceRegisteredByActor
// uses: FNameToString = 0x1405cb260
// uses: StringIntMapFindId = 0x14029ed40
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"

struct FSetElementId
{
    int32 Index;
};

FString* FNameToString(const FName* name, FString* outString);
FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString* key);
void FMemoryFree(void* ptr);

bool ATS_Manager::HasEntrenceRegisteredByActor(class ATS_TunnelEntrence* const& entranceActor)
{
    FName name = entranceActor->namePrivate;
    FString nameStr;
    FNameToString(&name, &nameStr);
    FSetElementId id;
    bool result = StringIntMapFindId(EntrancesIndex_raw, &id, &nameStr)->Index != -1;
    if (nameStr.Text.Data)
        FMemoryFree(nameStr.Text.Data);
    return result;
}
