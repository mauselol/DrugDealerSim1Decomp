// address: 0x14048a4d0
// name: ATS_Manager::ReopenEntrance
// attempt: 672 of 813 bytes right, 200 of 210 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FStringResize = 0x140246870
// uses: FCString_Stricmp = 0x1402e0990
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
#include "types/ATS_Manager.h"

uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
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

    // TString: copy constructor and destructor of FString.
    struct FStringValue
    {
        TArray<wchar_t> Text;

        __forceinline FStringValue(const FStringValue& Other)
        {
            TArray<wchar_t> Copy;
            int32 Num = Other.Text.Num;
            const wchar_t* Data = Other.Text.Data;
            Copy.Data = 0;
            Copy.Num = Num;
            if (Num)
            {
                FStringResize(&Copy, Num, 0);
                wchar_t* Dest = Copy.Data;
                FMemoryMove(Dest, Data, (uint64)Num + (uint64)Num);
                Copy.Data = Dest;
            }
            Text.Data = Copy.Data;
            Text.Num = Copy.Num;
            Text.Max = Num ? Copy.Max : 0;
        }
        __forceinline ~FStringValue()
        {
            if (Text.Data) FMemoryFree(Text.Data);
        }
        __forceinline const wchar_t* operator*() const { return Text.Num ? Text.Data : L""; }
    };

    __forceinline uint32 GetTypedHash(int32 Key) { return Key; }
    __forceinline uint32 GetTypedHash(const FStringValue& Key) { return StrihashDeprecated(*Key); }
    __forceinline bool Matches(int32 A, int32 B) { return A == B; }
    __forceinline bool Matches(const FStringValue& A, const FStringValue& B) { return FCString_Stricmp(*A, *B) == 0; }

    struct FHashAllocator
    {
        int32 InlineData[2];
        FSetElementId* SecondaryData;
        __forceinline FSetElementId* GetAllocation() const
        {
            uint64 A = reinterpret_cast<uint64>(SecondaryData);
            return reinterpret_cast<FSetElementId*>(A | (-(int64)!A & reinterpret_cast<uint64>(InlineData)));
        }
    };

    template <class K, class V> struct TMapView
    {
        struct FPair
        {
            K Key;
            V Value;
        };
        struct FElement
        {
            FPair Pair;
            FSetElementId HashNextId;
            int32 HashIndex;
        };
        TArray<FElement> Elements;
        uint8 AllocationFlags[0x20];
        int32 FirstFreeIndex;
        int32 NumFreeIndices;
        FHashAllocator Hash;
        int32 HashSize;

        __forceinline FSetElementId& GetTypedHashBucket(int32 HashIndex) const
        {
            return Hash.GetAllocation()[HashIndex & (HashSize - 1)];
        }
        __forceinline FSetElementId FindId(const K& Key) const
        {
            if (Elements.Num - NumFreeIndices)
            {
                for (FSetElementId Id = GetTypedHashBucket(GetTypedHash(Key)); Id.IsValidId(); Id = Elements.Data[Id.Index].HashNextId)
                {
                    if (Matches(Elements.Data[Id.Index].Pair.Key, Key)) return Id;
                }
            }
            return FSetElementId(-1);
        }
        __forceinline bool Contains(const K& Key) const { return FindId(Key).IsValidId(); }
        __forceinline FElement* FindPair(const K& Key) const
        {
            FSetElementId Id = FindId(Key);
            if (Id.IsValidId()) return &Elements.Data[Id.Index];
            return 0;
        }
        __forceinline V& FindChecked(const K& Key) const { FElement* Pair = FindPair(Key); return Pair->Pair.Value; }
    };
}

static __forceinline bool CheckEntrance(ATS_Manager& Manager, const FStringValue& Name, int32 actorIndex)
{
    typedef TMapView<FStringValue, int32> FIndexMap;
    const FStringValue Key = Name;
    bool Result;
    if (reinterpret_cast<FIndexMap*>(Manager.EntrancesIndex_raw)->Contains(Key) && reinterpret_cast<FIndexMap*>(Manager.EntrancesIndex_raw)->FindChecked(Key) == actorIndex)
        Result = Manager.TranslateActorToDataIndex(actorIndex) >= 0;
    else
        Result = false;
    return Result;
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
            auto & entIndexBValue = conn.EntIndexB;
            if (entIndexBValue == actorIndex)
            {
                conn.RaidedEntranceB = false;
            }
        }
    }

    typedef TMapView<int32, FStringValue> FNameMap;
    if (reinterpret_cast<FNameMap*>(EntrencesReverseIndex_raw)->Contains(actorIndex))
        return CheckEntrance(*this, reinterpret_cast<FNameMap*>(EntrencesReverseIndex_raw)->FindChecked(actorIndex), actorIndex);
    return false;
}
