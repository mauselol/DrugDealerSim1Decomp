// address: 0x140488650
// name: ATS_Manager::RegisterNewEntrance
// attempt: 114 of 282 bytes right, 36 of 67 instructions match
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: FNameToString = 0x1405cb260
// uses: FCrcStrihash = 0x14023a210
// uses: FStringStricmp = 0x1402e0990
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
    int32 Pad;
    int32 HashNextId;
    int32 HashIndex;
};

struct FHashBuckets
{
    int32 Inline[2];
    int32* Secondary;
};

// The part of TMap<FString, int32> that a lookup reads.
struct FStringIntMap
{
    FStringIntMapElement* Elements;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;
    FHashBuckets Hash;
    int32 HashSize;
};

void FNameToString(const FName* name, FString* outString);
int32 FCrcStrihash(const wchar_t* text);
int32 FStringStricmp(const wchar_t* a, const wchar_t* b);
void FMemoryFree(void* ptr);

static inline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

static inline const int32* GetBuckets(const FHashBuckets& hash)
{
    return hash.Secondary ? hash.Secondary : hash.Inline;
}

static inline int32 FirstId(const FStringIntMap& map, int32 hash)
{
    size_t mask = map.HashSize - 1;
    return GetBuckets(map.Hash)[hash & mask];
}

static inline FSetElementId FindId(const FStringIntMap& map, const FString& key)
{
    if (map.Num - map.NumFreeIndices != 0)
    {
        for (int32 id = FirstId(map, FCrcStrihash(Chars(key))); id != -1; id = map.Elements[id].HashNextId)
        {
            if (FStringStricmp(Chars(map.Elements[id].Key), Chars(key)) == 0)
                return FSetElementId{ id };
        }
    }
    return FSetElementId{ -1 };
}

bool ATS_Manager::RegisterNewEntrance(class ATS_TunnelEntrence* entranceActor)
{
    ATS_TunnelEntrence* actor = entranceActor;
    RegisterOnLoadTunnel(entranceActor);

    FName name = actor->namePrivate;
    FString nameStr;
    FNameToString(&name, &nameStr);
    bool result = FindId(*(const FStringIntMap*)EntDataIndex_raw, nameStr).Index != -1;
    if (nameStr.Text.Data)
        FMemoryFree(nameStr.Text.Data);
    return result;
}
