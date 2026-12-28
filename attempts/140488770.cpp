// address: 0x140488770
// name: ATS_Manager::RegisterOnLoadTunnel
// attempt: 254 of 1723 bytes right, 112 of 435 instructions match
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
// uses: memcpy = 0x141e3e34a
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

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
};

}
struct Unknown_PointerMap
{
    FSetElementId Unknown_140475070(const void* key);
};

extern FVector ZeroVector;
uint32 StrihashDeprecated(const wchar_t*);
int32 FCString_Stricmp(const wchar_t*, const wchar_t*);
void FStringResize(TArray<wchar_t>*, int32, int32);
extern "C" void* memcpy(void*, const void*, size_t);
void FMemoryFree(void*);
void FNameToString(const FName*, FString*);
void TArray40ResizeGrow(TArray<FTS_EntrenceData>*, int32);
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
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    struct
    {
        FSetElementId Inline[2];
        FSetElementId* Secondary;
        __forceinline FSetElementId* GetAllocation()
        {
            uint64 a = (uint64)Secondary;
            return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));
        }
    } Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(const K& key)
    {
        if (Elements.Num - NumFreeIndices)
        {
            int32 h = HashKey(key);
            for (auto id = Hash.GetAllocation()[h & (HashSize - 1)];
                 id.Index != -1; id = Elements.Data[id.Index].HashNextId)
                if (Equal(Elements.Data[id.Index].Pair.Key, key)) return id;
        }
        return -1;
    }

    __forceinline V& operator[](const K& key)
    {
        auto id = FindId(key);
        FElement* entry = id.Index != -1 ? Elements.Data + id.Index : nullptr;
        return entry->Pair.Value;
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

__forceinline void SetIndex(FNameIndex& map, const FString& name, const int32& index)
{
    if (map.FindId(name).Index == -1) AddIndex(map, name, index);
    else map[name] = index;
}

__forceinline void CopyString(FString& dest, const FString& src)
{
    int32 n = src.Text.Num;
    const wchar_t* data = src.Text.Data;
    int32 oldMax = dest.Text.Max;
    dest.Text.Num = n;
    if (n || oldMax)
    {
        FStringResize(&dest.Text, n, oldMax);
        memcpy(dest.Text.Data, data, n * sizeof(wchar_t));
    }
    else dest.Text.Max = 0;
}

__forceinline void SetReverse(FReverseIndex& map, const int32& index, const FString& name)
{
    if (map.FindId(index).Index == -1)
    {
        struct { const int32* Key; const FString* Value; } pair = { &index, &name };
        FSetElementId id;
        Unknown_14045bbe0(&map, &id, &pair, nullptr);
    }
    else
    {
        FString& dest = map[index];
        if (&dest != &name) CopyString(dest, name);
    }
}

__forceinline FVector Location(const USceneComponent* root)
{
    __m128 v = _mm_loadu_ps(root->Translation);
    return { v.m128_f32[0], v.m128_f32[1], v.m128_f32[2] };
}

__forceinline int32 Append(TArray<FTS_EntrenceData>& list, const FVector& location, const FString& name, int32 index)
{
    int32 i = list.Num++;
    if (list.Num > list.Max) TArray40ResizeGrow(&list, i);
    auto& dest = list.Data[i];
    dest.EntrenaceLoc = location;
    dest.EntrenceName.Text.Data = nullptr;
    int32 n = name.Text.Num;
    dest.EntrenceName.Text.Num = n;
    if (n)
    {
        FStringResize(&dest.EntrenceName.Text, n, 0);
        memcpy(dest.EntrenceName.Text.Data, name.Text.Data, n * sizeof(wchar_t));
    }
    else dest.EntrenceName.Text.Max = 0;
    dest.EntranceActorIndex = index;
    return i;
}

struct FActorName : FString
{
    __forceinline FActorName() { Text.Data = nullptr; Text.Num = Text.Max = 0; }
    __forceinline FActorName(FName name) { FNameToString(&name, this); }
    __forceinline ~FActorName() { if (Text.Data) FMemoryFree(Text.Data); }
};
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
    FActorName name(entranceActor->namePrivate);
    FActorName dataName;
    auto root = entranceActor->RootComponent;
    FVector location = root ? Location(root) : ZeroVector;
    CopyString(dataName, name);
    int32 dataIndex = Append(EntrencesData, location, dataName, entranceActor->ManagerIndex);
    entranceActor->ManagerDataIndex = dataIndex;
    SetIndex(*(FNameIndex*)EntDataIndex_raw, name, dataIndex);
    if (((FNameIndex*)EntrancesIndex_raw)->FindId(name).Index == -1)
    {
        int32 index = NextIndexGen++;
        entranceActor->ManagerIndex = index;
        entranceActor->StartGameManaged = true;
        AddIndex(*(FNameIndex*)EntrancesIndex_raw, name, index);
        SetReverse(*(FReverseIndex*)EntrencesReverseIndex_raw, index, name);
        EntrencesData.Data[dataIndex].EntranceActorIndex = index;
    }
    else
    {
        int32 index = (*(FNameIndex*)EntrancesIndex_raw)[name];
        entranceActor->ManagerIndex = index;
        entranceActor->StartGameManaged = true;
        EntrencesData.Data[dataIndex].EntranceActorIndex = index;
    }
}
