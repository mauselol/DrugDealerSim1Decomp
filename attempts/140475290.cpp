// address: 0x140475290
// name: TMapFindId
// attempt: 223 of 224 bytes right, 61 of 62 instructions match
// uses: FCrcStrihash = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
#include "core.h"

uint32 FCrcStrihash(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);

// A TMap with FString keys: 32-byte elements, then the free count and the hash buckets.
struct FStringMapElement {
    FString Key;
    uint8 Value[0x8];
    int32 HashNextId;
    int32 HashIndex;
};

struct FHashAllocator {
    int32 InlineData[2];
    int32* SecondaryData;
};

struct FStringMap {
    FStringMapElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;           // 0x34
    FHashAllocator Hash;            // 0x38
    int32 HashSize;                 // 0x48
};

struct FSetElementId {
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
};

static __forceinline int32* GetAllocation(FHashAllocator* hash)
{
    const uint64 a = reinterpret_cast<uint64>(hash->SecondaryData);
    return reinterpret_cast<int32*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(&hash->InlineData)));
}

int32* TMapFindId(FStringMap* map, int32* outId, FString* key)
{
    if (map->NumFreeIndices != map->Num)
    {
        uint32 hash = FCrcStrihash(key->Text.Num ? key->Text.Data : L"");
        for (FSetElementId id = GetAllocation(&map->Hash)[((int64)map->HashSize - 1) & (int32)hash]; id.Index != -1; id = map->Data[id.Index].HashNextId)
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
