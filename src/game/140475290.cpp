// address: 0x140475290
// name: TMapFindId
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
#include "core.h"

uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);

// A TMap with FString keys: 32-byte elements, then the free count and the hash buckets.
namespace {
struct FSetElementId {
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct FHashAllocator {
    int32 Inline[2];
    FSetElementId* Secondary;
    __forceinline FSetElementId* GetAllocation() const
    {
        uint64 a = (uint64)Secondary;
        return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));
    }
};

struct FStringMapElement {
    FString Key;
    uint8 Value[0x8];
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FStringMap {
    FStringMapElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;           // 0x34
    FHashAllocator Hash;            // 0x38
    int32 HashSize;                 // 0x48
};
}

int32* TMapFindId(void* mapPtr, int32* outId, FString* key)
{
    FStringMap* map = (FStringMap*)mapPtr;
    if (map->Num - map->NumFreeIndices)
    {
        int32 hash = StrihashDeprecated(key->Text.Num ? key->Text.Data : L"");
        for (FSetElementId id = map->Hash.GetAllocation()[hash & (map->HashSize - 1)]; id.IsValidId(); id = map->Data[id.Index].HashNextId)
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
