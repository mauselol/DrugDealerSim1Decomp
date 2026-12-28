// address: 0x14048a4d0
// name: ATS_Manager::ReopenEntrance
// attempt: 130 of 813 bytes right, 65 of 210 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FStringResize = 0x140246870
// uses: FCString_Stricmp = 0x1402e0990
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
#include "types/ATS_Manager.h"

struct FReverseElement
{
    int32 Key;
    FString Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FIndexElement
{
    FString Key;
    int32 Value;
    uint8 unknown_14[0x4];
    int32 HashNextId;
    int32 HashIndex;
};

struct FHashAllocator
{
    int32 Inline;
    uint8 unknown_004[0x4];
    int32* Secondary;
};

// The part of a TMap these lookups read.
template <class T> struct FMapView
{
    TArray<T> Elements;
    uint8 unknown_10[0x24];
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const wchar_t* src, uint64 size);
void FMemoryFree(void* ptr);

static __forceinline const wchar_t* Chars(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

namespace
{
struct FNameCopy
{
    FString String;

    __forceinline FNameCopy(const FString& source)
    {
        int32 num = source.Text.Num;
        const wchar_t* data = source.Text.Data;
        String.Text.Data = 0;
        String.Text.Num = num;
        if (num)
        {
            FStringResize(&String.Text, num, 0);
            FMemoryMove(String.Text.Data, data, (uint64)num + (uint64)num);
        }
        else
        {
            String.Text.Max = 0;
        }
    }

    __forceinline ~FNameCopy()
    {
        if (String.Text.Data)
        {
            FMemoryFree(String.Text.Data);
        }
    }
};
}

static inline int32* GetAllocation(FHashAllocator* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((uint64)hash->Secondary | (inlineMask & (uint64)&hash->Inline));
}

template <class T> static inline int32 Bucket(FMapView<T>& map, int32 hash)
{
    return GetAllocation(&map.Hash)[hash & ((int64)map.HashSize - 1)];
}

static __forceinline FSetElementId FindIdByActor(FMapView<FReverseElement>& map, int32 key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (int32 id = Bucket(map, key); id != -1; id = map.Elements.Data[id].HashNextId)
        {
            if (map.Elements.Data[id].Key == key)
            {
                return FSetElementId(id);
            }
        }
    }
    return FSetElementId(-1);
}

static __forceinline FReverseElement* FindByActor(FMapView<FReverseElement>& map, int32 key)
{
    int32 id = FindIdByActor(map, key).Index;
    return id != -1 ? &map.Elements.Data[id] : nullptr;
}

static __forceinline FSetElementId FindIdByName(FMapView<FIndexElement>& map, const FString& key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        for (int32 id = Bucket(map, StrihashDeprecated(Chars(key))); id != -1; id = map.Elements.Data[id].HashNextId)
        {
            if (FCString_Stricmp(Chars(map.Elements.Data[id].Key), Chars(key)) == 0)
            {
                return FSetElementId(id);
            }
        }
    }
    return FSetElementId(-1);
}

static __forceinline FIndexElement* FindByName(FMapView<FIndexElement>& map, const FString& key)
{
    int32 id = FindIdByName(map, key).Index;
    return id != -1 ? &map.Elements.Data[id] : nullptr;
}

bool ATS_Manager::ReopenEntrance(int32 actorIndex)
{
    if (EntConnections.Num >= 1)
    {
        for (FTS_ConnectionData& conn : EntConnections)
        {
            if (conn.EntIndexA == actorIndex)
            {
                conn.RaidedEntranceA = false;
            }
            if (conn.EntIndexB == actorIndex)
            {
                conn.RaidedEntranceB = false;
            }
        }
    }

    FMapView<FReverseElement>& names = reinterpret_cast<FMapView<FReverseElement>&>(EntrencesReverseIndex_raw);
    FMapView<FIndexElement>& entrances = reinterpret_cast<FMapView<FIndexElement>&>(EntrancesIndex_raw);
    if (FindIdByActor(names, actorIndex).IsValidId())
    {
        FNameCopy name(FindByActor(names, actorIndex)->Value);
        const FString key = name.String;
        if (FindIdByName(entrances, key).IsValidId() && FindByName(entrances, key)->Value == actorIndex)
        {
            return TranslateActorToDataIndex(actorIndex) >= 0;
        }
    }
    return false;
}
