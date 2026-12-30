// address: 0x140488770
// name: ATS_Manager::RegisterOnLoadTunnel
// attempt: 717 of 1723 bytes right, 266 of 435 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FStringResize = 0x140246870
// uses: FCString_Stricmp = 0x1402e0990
// uses: AddEntrancePointer = 0x14045a320
// uses: Unknown_14045bbe0 = 0x14045bbe0
// uses: AddStringIndex = 0x14045c190
// uses: Unknown_PointerMap::Unknown_140475070 = 0x140475070
// uses: TArray40ResizeGrow = 0x14048ba00
// uses: FMemoryFree = 0x1404ec100
// uses: FNameToString = 0x1405cb260
// uses: FMemoryMove = 0x141e3e34a
// uses: ZeroVector = 0x142ddaac0
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"
#include <intrin.h>

class USceneComponent
{
public:
    uint8 unknown_000[0x190];
    float Translation[4];
};

struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
};

struct Unknown_PointerMap
{
    FSetElementId Unknown_140475070(const void* key);
};

extern FVector ZeroVector;
uint32 StrihashDeprecated(const wchar_t*);
int32 FCString_Stricmp(const wchar_t*, const wchar_t*);
void FStringResize(TArray<wchar_t>*, int32, int32);
void* FMemoryMove(void*, const void*, uint64);
void FMemoryFree(void*);
FString* FNameToString(const FName*, FString*);
struct FElem40;
void TArray40ResizeGrow(TArray<FElem40>*);
void AddEntrancePointer(void*, FSetElementId*, ATS_TunnelEntrence* const*, bool*);
void AddStringIndex(void*, FSetElementId*, const void*, bool*);
void Unknown_14045bbe0(void*, FSetElementId*, const void*, bool*);

namespace {
__forceinline const wchar_t* Text(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

__forceinline int32 HashKey(const FString& s) { return StrihashDeprecated(Text(s)); }
__forceinline int32 HashKey(int32 index) { return index; }
__forceinline bool Equal(int32 a, int32 b) { return a == b; }
__forceinline bool Equal(const FString& a, const FString& b)
{
    return FCString_Stricmp(Text(a), Text(b)) == 0;
}

template<class K, class V>
struct TIndexMap
{
    struct FElement
    {
        struct { K Key; V Value; } Pair;
        FSetElementId HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex, NumFreeIndices;
    struct
    {
        FSetElementId Inline[2];
        FSetElementId* Secondary;
        __forceinline FSetElementId* GetAllocation() const
        {
            uint64 a = (uint64)Secondary;
            return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));
        }
    } Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(const K& key) const
    {
        if (Elements.Num - NumFreeIndices)
        {
            int32 h = HashKey(key);
            for (auto id = Hash.GetAllocation()[h & ((int64)HashSize - 1)];
                 id.Index != -1; id = Elements.Data[id.Index].HashNextId)
                if (Equal(Elements.Data[id.Index].Pair.Key, key)) return id;
        }
        return FSetElementId(-1);
    }

    __forceinline bool Contains(const K& key) const
    {
        return FindId(key).Index != -1;
    }

    __forceinline FElement* Find(const K& key)
    {
        auto id = FindId(key);
        if (id.Index != -1) return &Elements.Data[id.Index];
        return nullptr;
    }

    __forceinline V& operator[](const K& key)
    {
        return Find(key)->Pair.Value;
    }
};

using FNameIndex = TIndexMap<FString, int32>;
using FReverseIndex = TIndexMap<int32, FString>;

__forceinline void AddIndex(FNameIndex& map, const FString& name, const int32& index)
{
    struct { const FString* Key; const int32* Value; } pair = { &name, &index };
    FSetElementId id;
    AddStringIndex(&map, &id, &pair, nullptr);
}

__forceinline void CopyToEmpty(TArray<wchar_t>& dest, const wchar_t* chars, int32 n, int32 oldMax)
{
    dest.Num = n;
    if (n || oldMax)
    {
        FStringResize(&dest, n, oldMax);
        FMemoryMove(dest.Data, chars, n * sizeof(wchar_t));
    }
    else dest.Max = 0;
}

__forceinline void Assign(FString& dest, const FString& src)
{
    if (&dest != &src)
        CopyToEmpty(dest.Text, src.Text.Data, src.Text.Num, dest.Text.Max);
}

__forceinline void AddReverse(FReverseIndex& map, const int32& index, const FString& name)
{
    struct { const int32* Key; const FString* Value; } pair = { &index, &name };
    FSetElementId id;
    Unknown_14045bbe0(&map, &id, &pair, nullptr);
}

struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
};

__forceinline FVectorValue Location(const USceneComponent* root)
{
    __m128 v = _mm_loadu_ps(root->Translation);
    FVectorValue location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

struct FEntranceData
{
    FVectorValue EntrenaceLoc;
    FString EntrenceName;
    int32 EntranceActorIndex;
    __forceinline FEntranceData()
    {
        EntrenceName.Text.Data = nullptr;
        EntrenceName.Text.Max = 0;
        EntranceActorIndex = -1;
    }
    __forceinline ~FEntranceData()
    {
        if (EntrenceName.Text.Data) FMemoryFree(EntrenceName.Text.Data);
    }
};

struct FScopedName : FString
{
    __forceinline ~FScopedName() { if (Text.Data) FMemoryFree(Text.Data); }
};

__forceinline int32 Append(TArray<FTS_EntrenceData>& list, const FEntranceData& data)
{
    const auto location = data.EntrenaceLoc;
    int32 n = data.EntrenceName.Text.Num;
    const int32 index = data.EntranceActorIndex;
    int32 i = list.Num++;
    if (list.Num > list.Max) TArray40ResizeGrow(reinterpret_cast<TArray<FElem40>*>(&list));
    auto* entries = list.Data;
    entries[i].EntrenaceLoc = location;
    entries[i].EntrenceName.Text.Data = nullptr;
    CopyToEmpty(entries[i].EntrenceName.Text, data.EntrenceName.Text.Data, n, 0);
    entries[i].EntranceActorIndex = index;
    return i;
}

}

void ATS_Manager::RegisterOnLoadTunnel(ATS_TunnelEntrence* const& entranceActor)
{
    if (entranceActor->ManagerPtr != this) entranceActor->ManagerPtr = this;
    if (entranceActor->UserTunnel != true) return;
    if (((Unknown_PointerMap*)MapUserEntrences_raw)->Unknown_140475070(entranceActor).Index == -1)
    {
        FSetElementId id;
        AddEntrancePointer(MapUserEntrences_raw, &id, &entranceActor, nullptr);
    }
    FScopedName name;
    FNameToString(&entranceActor->namePrivate, &name);
    FEntranceData data;
    auto root = entranceActor->RootComponent;
    data.EntrenaceLoc = root ? Location(root) : reinterpret_cast<const FVectorValue&>(ZeroVector);
    Assign(data.EntrenceName, name);
    data.EntranceActorIndex = entranceActor->ManagerIndex;
    int32 dataIndex = Append(EntrencesData, data);
    entranceActor->ManagerDataIndex = dataIndex;
    if (reinterpret_cast<const FNameIndex*>(EntDataIndex_raw)->Contains(name))
        (*reinterpret_cast<FNameIndex*>(EntDataIndex_raw))[name] = dataIndex;
    else
        AddIndex(*reinterpret_cast<FNameIndex*>(EntDataIndex_raw), name, dataIndex);
    if (reinterpret_cast<const FNameIndex*>(EntrancesIndex_raw)->Contains(name))
    {
        int32 index = (*reinterpret_cast<FNameIndex*>(EntrancesIndex_raw))[name];
        auto* actor = entranceActor;
        actor->StartGameManaged = true;
        actor->ManagerIndex = index;
        EntrencesData.Data[dataIndex].EntranceActorIndex = index;
    }
    else
    {
        int32 index = NextIndexGen++;
        auto* actor = entranceActor;
        actor->ManagerIndex = index;
        actor->StartGameManaged = true;
        AddIndex(*reinterpret_cast<FNameIndex*>(EntrancesIndex_raw), name, index);
        if (!reinterpret_cast<const FReverseIndex*>(EntrencesReverseIndex_raw)->Contains(index))
            AddReverse(*reinterpret_cast<FReverseIndex*>(EntrencesReverseIndex_raw), index, name);
        else
        {
            Assign((*reinterpret_cast<FReverseIndex*>(EntrencesReverseIndex_raw))[index], name);
        }
        EntrencesData.Data[dataIndex].EntranceActorIndex = index;
    }
}
