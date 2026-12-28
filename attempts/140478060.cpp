// address: 0x140478060
// name: ATS_Manager::GetEntranceName
// attempt: 80 of 313 bytes right, 39 of 85 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FStringCopyConstruct = 0x14024f5d0
#include "types/ATS_Manager.h"

struct FSetElementId { int32 Index; };

struct FIntStringElement
{
    int32 Key;
    FString Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct HashAllocation
{
    int32 Inline;
    int32* Secondary;

};

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);

static __forceinline FSetElementId* IfAThenAElseB(int32* a, const int32* b)
{
    return (FSetElementId*)((uint64)a | (a == nullptr ? (uint64)b : 0));
}

static inline FSetElementId* GetHash(const HashAllocation& a)
{
    return IfAThenAElseB(a.Secondary, &a.Inline);
}

static __forceinline void AddUninitialized(TArray<wchar_t>& arr, int32 count)
{
    int32 oldNum = arr.Num;
    arr.Num = oldNum + count;
    if (arr.Num > arr.Max)
        TArrayWCharResizeGrow(&arr, oldNum);
}

struct IntStringMap
{
    TArray<FIntStringElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    HashAllocation Hash;
    int32 HashSize;
};

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void FMemoryCopy(void* dest, const void* source, uint64 size);
void FStringCopyConstruct(FString* dest, const FString& source);

static inline FSetElementId FindId(const IntStringMap& map, const int32& key)
{
    if (map.Elements.Num - map.NumFreeIndices != 0)
    {
        for (FSetElementId id = GetHash(map.Hash)[key & ((int64)map.HashSize - 1)]; id.Index != -1;
             id = map.Elements.Data[id.Index].HashNextId)
        {
            if (map.Elements.Data[id.Index].Key == key) return id;
        }
    }
    return {-1};
}

static inline const FIntStringElement* FindPair(const IntStringMap& map, const int32& key)
{
    FSetElementId id = FindId(map, key);
    if (id.Index != -1)
        return &map.Elements.Data[id.Index];
    return 0;
}

FString ATS_Manager::GetEntranceName(int32 entranceIndex)
{
    const IntStringMap& map = *reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw);
    FString result;
    if (FindId(map, entranceIndex).Index == -1)
    {
        result.Text.Data = 0;
        result.Text.Num = 0;
        result.Text.Max = 0;
        AddUninitialized(result.Text, 27);
        FMemoryCopy(result.Text.Data, L"NOT FOUND IN REVERSE INDEX", 54);
    }
    else
    {
        FStringCopyConstruct(&result, FindPair(map, entranceIndex)->Value);
    }
    return result;
}
