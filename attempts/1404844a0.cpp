// address: 0x1404844a0
// name: ATS_Manager::PrintConnData
// attempt: 56 of 886 bytes right, 36 of 219 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FStringResize = 0x140246870
// uses: FMemoryMove = 0x141e3e34a
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void* FMemoryCopy(void* dst, const wchar_t* src, int32 size);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const wchar_t* src, uint64 size);
void FMemoryFree(void* ptr);

struct FSetElementId
{
    int32 Index;
};

struct FIndexNamePair
{
    int32 Key;
    FString Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHashAllocation
{
    int32 InlineData;
    int32* SecondaryData;
};

// Layout of a TMap<int32, FString>.
struct FIndexNameMap
{
    TArray<FIndexNamePair> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

static inline const int32* GetAllocation(const FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<const int32*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static inline FSetElementId GetTypedHash(const FIndexNameMap& map, const int32& key)
{
    FSetElementId id;
    id.Index = GetAllocation(map.Hash)[key & ((int64)map.HashSize - 1)];
    return id;
}

static inline FSetElementId FindId(const FIndexNameMap& map, const int32& key)
{
    if (map.NumFreeIndices != map.Elements.Num)
    {
        for (FSetElementId id = GetTypedHash(map, key); id.Index != -1; id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key)
                return id;
        }
    }
    FSetElementId none;
    none.Index = -1;
    return none;
}

static inline bool Contains(const FIndexNameMap& map, const int32& key)
{
    return FindId(map, key).Index != -1;
}

static inline const FIndexNamePair* FindPair(const FIndexNameMap& map, const int32& key)
{
    FSetElementId id = FindId(map, key);
    return id.Index != -1 ? &map.Elements.Data[id.Index] : 0;
}

static inline void InitName(FString* name, const wchar_t* text)
{
    name->Text.Data = 0;
    name->Text.Num = 8;
    name->Text.Max = 0;
    TArrayWCharResizeGrow(&name->Text, 0);
    FMemoryCopy(name->Text.Data, text, 16);
}

static inline void CopyFString(FString* dst, const FString* src)
{
    if (dst == src)
    {
        return;
    }
    uint32 num = src->Text.Num;
    const wchar_t* data = src->Text.Data;
    int64 oldMax = dst->Text.Max;
    dst->Text.Num = num;
    if (num == 0 && oldMax == 0)
    {
        dst->Text.Max = 0;
        return;
    }
    FStringResize(&dst->Text, num, oldMax);
    FMemoryMove(dst->Text.Data, data, (uint64)num + (uint64)num);
}

static inline void FreeFString(FString* name)
{
    if (name->Text.Data)
    {
        FMemoryFree(name->Text.Data);
    }
}

void ATS_Manager::PrintConnData()
{
    if (EntConnections.Num < 1)
        return;
    const FIndexNameMap& names = *reinterpret_cast<const FIndexNameMap*>(EntrencesReverseIndex_raw);
    for (const FTS_ConnectionData& conn : EntConnections)
    {
        FString nameA;
        InitName(&nameA, L"NoNameA");
        FString nameB;
        InitName(&nameB, L"NoNameB");
        if (Contains(names, conn.EntIndexA))
            CopyFString(&nameA, &FindPair(names, conn.EntIndexA)->Value);
        if (Contains(names, conn.EntIndexB))
            CopyFString(&nameB, &FindPair(names, conn.EntIndexB)->Value);
        FreeFString(&nameB);
        FreeFString(&nameA);
    }
}
