// address: 0x14047b2d0
// name: ATS_Manager::HasEntrenceRegistered
// uses: StringIntMapFindId = 0x14029ed40
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FSetElementId
{
    int32 Index;
};

FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString* key);
void FMemoryFree(void* ptr);

bool ATS_Manager::HasEntrenceRegistered(FString name)
{
    FSetElementId id;
    bool result = StringIntMapFindId(EntrancesIndex_raw, &id, &name)->Index != -1;
    if (name.Text.Data)
        FMemoryFree(name.Text.Data);
    return result;
}
