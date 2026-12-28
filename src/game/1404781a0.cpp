// address: 0x1404781a0
// name: ATS_Manager::GetEntrenceInnerIndex
// uses: StringIntMapFindId = 0x14029ed40
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FSetElementId { int32 Index; };

struct FStringIntElement
{
    FString Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString& key);
void FMemoryFree(void* ptr);

static inline bool Contains(const void* map, const FString& key)
{
    FSetElementId id;
    return StringIntMapFindId(map, &id, key)->Index != -1;
}

static inline FStringIntElement* FindPair(const void* map, const FString& key)
{
    FSetElementId id;
    StringIntMapFindId(map, &id, key);
    if (id.Index != -1)
        return &(*(FStringIntElement* const*)map)[id.Index];
    return 0;
}

int32 ATS_Manager::GetEntrenceInnerIndex(FString name)
{
    if (!Contains(EntrancesIndex_raw, name))
    {
        if (name.Text.Data) FMemoryFree(name.Text.Data);
        return -1;
    }
    const int32 result = FindPair(EntrancesIndex_raw, name)->Value;
    if (name.Text.Data) FMemoryFree(name.Text.Data);
    return result;
}
