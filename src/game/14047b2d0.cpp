// address: 0x14047b2d0
// name: Unknown_14047b2d0
// uses: StringIntMapFindId = 0x14029ed40
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FSetElementId
{
    int32 Index;
};

FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString* key);
void FMemoryFree(void* ptr);
bool Unknown_14047b2d0(ATS_Manager* aThis, FString* key)
{
    FSetElementId id;
    bool result = StringIntMapFindId(aThis->EntrancesIndex_raw, &id, key)->Index != -1;
    if (key->Text.Data != nullptr)
        FMemoryFree(key->Text.Data);
    return result;
}
