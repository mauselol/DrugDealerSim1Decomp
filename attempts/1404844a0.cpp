// address: 0x1404844a0
// name: ATS_Manager::PrintConnData
// attempt: 190 of 886 bytes right, 84 of 219 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FStringResize = 0x140246870
// uses: FMemoryMove = 0x141e3e34a
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void* FMemoryCopy(void* dst, const void* src, uint64 size);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);
void FMemoryFree(void* ptr);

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
        if (Elements.Num - NumFreeIndices > 0)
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

void ATS_Manager::PrintConnData()
{
    if (EntConnections.Num >= 1)
    {
        for (const FTS_ConnectionData& conn : EntConnections)
        {
            FString nameA;
            nameA.Text.Data = 0;
            nameA.Text.Num = 8;
            nameA.Text.Max = 0;
            TArrayWCharResizeGrow(&nameA.Text, 0);
            wchar_t* dataA = nameA.Text.Data;
            FMemoryCopy(dataA, L"NoNameA", 16);
            FString nameB;
            nameB.Text.Data = 0;
            nameB.Text.Num = 8;
            nameB.Text.Max = 0;
            TArrayWCharResizeGrow(&nameB.Text, 0);
            wchar_t* dataB = nameB.Text.Data;
            FMemoryCopy(dataB, L"NoNameB", 16);
            if (reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw)->Contains(conn.EntIndexA))
            {
                const FString* src = &(*reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw))[conn.EntIndexA];
                if (&nameA != src)
                {
                    int32 num = src->Text.Num;
                    int32 oldMax = nameA.Text.Max;
                    nameA.Text.Num = num;
                    const wchar_t* text = src->Text.Data;
                    if (num == 0 && oldMax == 0)
                        nameA.Text.Max = 0;
                    else
                    {
                        FStringResize(&nameA.Text, num, oldMax);
                        dataA = nameA.Text.Data;
                        FMemoryMove(dataA, text, (uint64)num + (uint64)num);
                    }
                }
            }
            if (reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw)->Contains(conn.EntIndexB))
            {
                const FString* src = &(*reinterpret_cast<const IntStringMap*>(EntrencesReverseIndex_raw))[conn.EntIndexB];
                if (&nameB != src)
                {
                    int32 num = src->Text.Num;
                    const wchar_t* text = src->Text.Data;
                    int32 oldMax = nameB.Text.Max;
                    nameB.Text.Num = num;
                    if (num == 0 && oldMax == 0)
                        nameB.Text.Max = 0;
                    else
                    {
                        FStringResize(&nameB.Text, num, oldMax);
                        dataB = nameB.Text.Data;
                        FMemoryMove(dataB, text, (uint64)num + (uint64)num);
                    }
                }
            }
            if (dataB)
                FMemoryFree(dataB);
            if (dataA)
                FMemoryFree(dataA);
        }
    }
}
