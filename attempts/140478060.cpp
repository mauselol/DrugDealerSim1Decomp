// address: 0x140478060
// name: ATS_Manager::GetEntranceName
// attempt: 153 of 313 bytes right, 64 of 85 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FStringCopyConstruct = 0x14024f5d0
#include "types/ATS_Manager.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct FIntStringElement
{
    struct
    {
        int32 Key;
        FString Value;
    } Pair;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHash
{
    FSetElementId Inline[2];
    FSetElementId* Secondary;
    __forceinline FSetElementId* GetAllocation() const
    {
        const uint64 a = reinterpret_cast<uint64>(Secondary);
        return reinterpret_cast<FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(Inline)));
    }
};

struct IntStringMap
{
    TArray<FIntStringElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    FHash Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(int32 key) const
    {
        if (Elements.Num - NumFreeIndices)
            for (FSetElementId id = Hash.GetAllocation()[key & (HashSize - 1)]; id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
                if (Elements.Data[id.Index].Pair.Key == key) return id;
        return FSetElementId(-1);
    }
    __forceinline const FIntStringElement* Find(int32 key) const
    {
        FSetElementId id = FindId(key);
        if (id.IsValidId()) return &Elements.Data[id.Index];
        return 0;
    }
    __forceinline bool Contains(int32 key) const { return FindId(key).IsValidId(); }
    __forceinline const FString& operator[](int32 key) const { return Find(key)->Pair.Value; }
};
}

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void FMemoryCopy(void* dest, const void* source, uint64 size);
void FStringCopyConstruct(FString* dest, const FString& source);

static __forceinline void AddUninitialized(TArray<wchar_t>& arr, int32 count)
{
    int32 oldNum = arr.Num;
    arr.Num = oldNum + count;
    if (arr.Num > arr.Max)
        TArrayWCharResizeGrow(&arr, oldNum);
}

FString ATS_Manager::GetEntranceName(int32 entranceIndex)
{
    FString result;
    if (!reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw)->Contains(entranceIndex))
    {
        result.Text.Data = 0;
        result.Text.Num = 0;
        AddUninitialized(result.Text, 27);
        FMemoryCopy(result.Text.Data, L"NOT FOUND IN REVERSE INDEX", 54);
    }
    else
    {
        FStringCopyConstruct(&result, (*reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw))[entranceIndex]);
    }
    return result;
}
