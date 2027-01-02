// address: 0x1404764d0
// name: ATS_Manager_GetConnectionStatesConst
// attempt: 698 of 2075 bytes right, 392 of 501 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: StrihashDeprecated = 0x14023a210
// uses: FStringResize = 0x140246870
// uses: FCString_Stricmp = 0x1402e0990
// uses: Unknown_1402e0e40 = 0x1402e0e40
// uses: ATS_Manager::ValidateActorIndex = 0x140493dd0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
#include "types/ATS_Manager.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
uint32 StrihashDeprecated(const wchar_t* text);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
FString* Unknown_1402e0e40(FString* dst, const FString* src);
void* FMemoryCopy(void* dst, const void* src, uint64 size);
void FMemoryFree(void* ptr);
void* FMemoryMove(void* dst, const void* src, uint64 size);

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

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
        Text.Max = Copy.Max;
    }
    __forceinline ~FStringValue()
    {
        if (Text.Data)
            FMemoryFree(Text.Data);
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

template <class K, class V>
struct TMapView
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
                if (Matches(Elements.Data[Id.Index].Pair.Key, Key))
                    return Id;
            }
        }
        return FSetElementId(-1);
    }
    __forceinline bool Contains(const K& Key) const { return FindId(Key).IsValidId(); }
    __forceinline FElement* FindPair(const K& Key) const
    {
        FSetElementId Id = FindId(Key);
        if (Id.IsValidId())
            return &Elements.Data[Id.Index];
        return 0;
    }
    __forceinline V& FindChecked(const K& Key) const
    {
        FElement* Pair = FindPair(Key);
        return Pair->Pair.Value;
    }
};

struct FConnectionState
{
    int32 ConnectionIndex;
    bool Valid;
    uint8 pad_05[3];
    int32 EntIndexA;
    int32 EntIndexB;
    bool ValidA;
    bool ValidB;
    uint8 pad_12[6];
    FString NameA;
    FString NameB;
    FVector LocA;
    FVector LocB;
    bool RaidedEntranceA;
    bool RaidedEntranceB;
    uint8 pad_52[2];
    float TotalDistance;
    float DugDistance;
    float MoneyForDig;
    bool Done;
    uint8 pad_61[3];
    float RaidedPerc;
};
}

static __forceinline void InitUndefinedString(FString& dst)
{
    TArray<wchar_t> tmp;
    tmp.Data = nullptr;
    tmp.Num = 10;
    tmp.Max = 0;
    TArrayWCharResizeGrow(&tmp, 0);
    wchar_t* d = tmp.Data;
    FMemoryCopy(d, L"undefined", 20);
    tmp.Data = d;
    if (&dst.Text != &tmp)
    {
        if (dst.Text.Data)
            FMemoryFree(dst.Text.Data);
        dst.Text.Num = tmp.Num;
        dst.Text.Data = tmp.Data;
        dst.Text.Max = tmp.Max;
        tmp.Data = nullptr;
    }
    if (tmp.Data)
        FMemoryFree(tmp.Data);
}

static __forceinline void FindDataIndex(ATS_Manager& Manager, const FStringValue& Name, int32& Result)
{
    typedef TMapView<FStringValue, int32> FIndexMap;
    const FStringValue Key = Name;
    if (reinterpret_cast<FIndexMap*>(Manager.EntDataIndex_raw)->Contains(Key))
        Result = reinterpret_cast<FIndexMap*>(Manager.EntDataIndex_raw)->FindChecked(Key);
}

static __forceinline void TranslateActorIndex(ATS_Manager& Manager, int32 actorIndex, int32& Result)
{
    typedef TMapView<int32, FStringValue> FNameMap;
    Result = -1;
    if (actorIndex >= 0 && reinterpret_cast<FNameMap*>(Manager.EntrencesReverseIndex_raw)->Contains(actorIndex))
        FindDataIndex(Manager, reinterpret_cast<FNameMap*>(Manager.EntrencesReverseIndex_raw)->FindChecked(actorIndex), Result);
}

void* ATS_Manager_GetConnectionStatesConst(ATS_Manager* self, void* outPtr, int32 connectionIndex)
{
    auto* out = static_cast<FConnectionState*>(outPtr);
    out->ConnectionIndex = -1;
    out->EntIndexA = -1;
    out->Valid = false;
    out->EntIndexB = -1;
    out->ValidA = false;
    out->ValidB = false;
    int32 idx = -1;

    out->NameA.Text.Data = nullptr;
    out->NameA.Text.Num = 0;
    out->NameA.Text.Max = 0;
    InitUndefinedString(out->NameA);

    out->NameB.Text.Data = nullptr;
    out->NameB.Text.Num = 0;
    out->NameB.Text.Max = 0;
    InitUndefinedString(out->NameB);

    out->LocA.X = 0.0f;
    out->LocA.Y = 0.0f;
    out->LocA.Z = 0.0f;
    out->LocB.X = 0.0f;
    out->LocB.Y = 0.0f;
    out->LocB.Z = 0.0f;
    out->RaidedEntranceA = false;
    out->RaidedEntranceB = false;
    out->TotalDistance = 0.0f;
    out->DugDistance = 0.0f;
    out->MoneyForDig = 0.0f;
    out->Done = false;
    out->RaidedPerc = 0.0f;

    out->ConnectionIndex = connectionIndex;
    if (connectionIndex < self->EntConnections.Num)
    {
        out->Valid = true;
        out->EntIndexA = self->EntConnections.Data[connectionIndex].EntIndexA;
        out->EntIndexB = self->EntConnections.Data[connectionIndex].EntIndexB;
        auto entIndexAValue2 = out->EntIndexA;
        out->ValidA = self->ValidateActorIndex(entIndexAValue2);
        auto entIndexBValue = out->EntIndexB;
        out->ValidB = self->ValidateActorIndex(entIndexBValue);

        if (out->ValidA == true)
        {
            auto entIndexAValue = out->EntIndexA;
            TranslateActorIndex(*self, entIndexAValue, idx);
            out->LocA = self->EntrencesData.Data[idx].EntrenaceLoc;
            Unknown_1402e0e40(&out->NameA, &self->EntrencesData.Data[idx].EntrenceName);
        }

        if (out->ValidB == true)
        {
            TranslateActorIndex(*self, out->EntIndexB, idx);
            out->LocB = self->EntrencesData.Data[idx].EntrenaceLoc;
            Unknown_1402e0e40(&out->NameB, &self->EntrencesData.Data[idx].EntrenceName);
        }

        out->RaidedEntranceA = self->EntConnections.Data[connectionIndex].RaidedEntranceA;
        out->TotalDistance = self->EntConnections.Data[connectionIndex].TotalDistance;
        out->RaidedEntranceB = self->EntConnections.Data[connectionIndex].RaidedEntranceB;
        out->DugDistance = self->EntConnections.Data[connectionIndex].DugDistance;
        out->MoneyForDig = self->EntConnections.Data[connectionIndex].MoneyForDig;
        out->Done = self->EntConnections.Data[connectionIndex].BeeingRaided;
        out->RaidedPerc = self->EntConnections.Data[connectionIndex].RaidedPerc;
    }

    return out;
}
