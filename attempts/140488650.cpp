// address: 0x140488650
// name: ATS_Manager::RegisterNewEntrance
// attempt: 275 of 282 bytes right, 60 of 67 instructions match
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: FNameToString = 0x1405cb260
// uses: FCrcStrihash = 0x14023a210
// uses: FStringStricmp = 0x1402e0990
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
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
    __forceinline const int32* GetAllocation() const
    {
        uint64 a = (uint64)Secondary;
        return (const int32*)(a | (-(int64)!a & (uint64)Inline));
    }
};

// The part of TMap<FString, int32> that a lookup reads.
struct FStringIntMapView
{
    TArray<FStringIntMapElement> Elements;
    uint8 unknown_010[0x24];
    int32 NumFreeIndices;
    FHashBuckets Hash;
    int32 HashSize;
};
}

void FNameToString(const FName* name, FString* outString);
int32 FCrcStrihash(const wchar_t* text);
int32 FStringStricmp(const wchar_t* a, const wchar_t* b);
void FMemoryFree(void* ptr);

static inline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

static inline FSetElementId FindId(FStringIntMapView& map, const FString& key)
{
    if (map.Elements.Num - map.NumFreeIndices)
    {
        int32 h = FCrcStrihash(Chars(key));
        int32 bucket = h & (map.HashSize - 1);
        for (FSetElementId id = map.Hash.GetAllocation()[bucket]; id.IsValidId(); id = map.Elements.Data[id.Index].HashNextId)
        {
            const FString& elemKey = map.Elements.Data[id.Index].Key;
            const wchar_t* b = Chars(key);
            const wchar_t* a = elemKey.Text.Num ? elemKey.Text.Data : L"";
            if (FStringStricmp(a, b) == 0)
                return id;
        }
    }
    return FSetElementId(-1);
}

bool ATS_Manager::RegisterNewEntrance(class ATS_TunnelEntrence* entranceActor)
{
    ATS_TunnelEntrence* actor = entranceActor;
    RegisterOnLoadTunnel(entranceActor);

    FName name = actor->namePrivate;
    FString nameStr;
    FNameToString(&name, &nameStr);
    bool result = FindId(*(FStringIntMapView*)EntDataIndex_raw, nameStr).IsValidId();
    if (nameStr.Text.Data)
        FMemoryFree(nameStr.Text.Data);
    return result;
}
