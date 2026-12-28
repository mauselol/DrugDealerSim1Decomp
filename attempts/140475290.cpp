// address: 0x140475290
// name: TMapFindId
// attempt: 179 of 224 bytes right, 42 of 62 instructions match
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

struct FStringMap {
    FStringMapElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;           // 0x34
    int32 InlineHash;               // 0x38
    uint8 unknown_03c[0x4];
    int32* Hash;                    // 0x40
    int32 HashSize;                 // 0x48
};

int32* TMapFindId(FStringMap* map, int32* outId, FString* key)
{
    if (map->NumFreeIndices != map->Num)
    {
        uint32 hash = FCrcStrihash(key->Text.Num ? key->Text.Data : L"");
        int32* buckets = map->Hash ? map->Hash : &map->InlineHash;
        for (int32 id = buckets[((int64)map->HashSize - 1) & (int32)hash]; id != -1; id = map->Data[id].HashNextId)
        {
            const FString& other = map->Data[id].Key;
            if (FCString_Stricmp(other.Text.Num ? other.Text.Data : L"", key->Text.Num ? key->Text.Data : L"") == 0)
            {
                *outId = id;
                return outId;
            }
        }
    }
    *outId = -1;
    return outId;
}
