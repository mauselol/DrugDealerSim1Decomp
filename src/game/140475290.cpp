// address: 0x140475290
// name: TMapFindId
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
#include "core.h"

uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);

struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
};

struct FStringMapElement
{
    FString Key;
    uint8 Value[0x8];
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHashAllocation
{
    FSetElementId Inline[2];
    FSetElementId* Secondary;
};

struct FStringMap
{
    FStringMapElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

static __forceinline FSetElementId* GetAllocation(const FHashAllocation& hash)
{
    const uint64 a = reinterpret_cast<uint64>(hash.Secondary);
    return reinterpret_cast<FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(hash.Inline)));
}

int32* TMapFindId(FStringMap* map, int32* outId, FString* key)
{
    if (map->Num - map->NumFreeIndices)
    {
        uint32 hash = StrihashDeprecated(key->Text.Num ? key->Text.Data : L"");
        for (FSetElementId id = GetAllocation(map->Hash)[((int64)map->HashSize - 1) & (int32)hash];
             id.Index != -1; id = map->Data[id.Index].HashNextId)
        {
            const FString& other = map->Data[id.Index].Key;
            if (FCString_Stricmp(other.Text.Num ? other.Text.Data : L"", key->Text.Num ? key->Text.Data : L"") == 0)
            {
                *outId = id.Index;
                return outId;
            }
        }
    }
    *outId = -1;
    return outId;
}
