// address: 0x140485e50
// name: UNextSingleton::ReasearchForStaticMeshes
// attempt: 207 of 4952 bytes right, 206 of 1234 instructions match
// uses: StepToNextActor = 0x1402e14f0
// uses: FMemoryFree = 0x1404ec100
// uses: FNameToString = 0x1405cb260
// uses: Unknown_14045c370 = 0x14045c370
// uses: Unknown_14045d350 = 0x14045d350
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: sub_1404afb70 = 0x1404afb70
// uses: sub_1404abc60 = 0x1404abc60
// uses: ATS_Manager::CalcNextIndexBasedOnIndex = 0x14046d150
// uses: sub_140466f80 = 0x140466f80
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_14045d2b0 = 0x14045d2b0
// uses: Unknown_14045dc10 = 0x14045dc10
// uses: Unknown_140465bc0 = 0x140465bc0
// uses: UNextSingleton::InitSystemsActors = 0x14047c7a0
// uses: BU_ManagerActorStaticClass = 0x14049dfd0
// uses: ABU_UpgradeLineActor::RefreshDetailsAfterLoad = 0x140488600
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: ATS_Manager::ValidateIndex = 0x1404940c0
// uses: EmptyString = 0x141f1d4bc
// uses: FCString_Stricmp = 0x1402e0990
// uses: FindFirstSetBit = 0x14023f060
// uses: FMemoryMove = 0x141e3e34a
// uses: FStringResize = 0x140246870
// uses: StrihashDeprecated = 0x14023a210
// uses: Unknown_14189e9c0 = 0x14189e9c0
// uses: Unknown_141774da0 = 0x141774da0
// uses: ??0FSearchState@@QEAA@PEAVUWorld@@U?$TSubclassOf@UAActor@@@@@Z = 0x1402e0ad0
// uses: GetActiveCollection = 0x14175d1a0
// uses: GetActorLevel = 0x141187090
// uses: GetLevelWorld = 0x1405b20f0
// uses: GetWorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: UNextSingleton::IsGridOperational = 0x14047d5e0
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: sub_14047e8d0 = 0x14047e8d0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: FMemory_Malloc = 0x1404f6660
// uses: sub_140471140 = 0x140471140
// uses: Unknown_140468960 = 0x140468960
// uses: ResetNextSingletonGlobal = 0x14048f110
// uses: sub_140471b30 = 0x140471b30
// uses: sub_1404748d0 = 0x1404748d0
#include "types/UNextSingleton.h"
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"
#include "types/FStringIntMap.h"
#include "types/ABU_UpgradeLineActor.h"
#include <intrin.h>
struct FClassBaseChain
{
    FClassBaseChain** Bases;
    int32 Depth;
};

// The class test compares addresses of this base part, without a null check.
struct FClassFields
{
    uint8 unknown_000[0x88];
};

class UClass : public FClassFields, public FClassBaseChain      // chain at 0x088
{
};

struct UObject
{
    void* VTable;
    int32 ObjectFlags;
    int32 TableIndex;                                           // 0x00c
    UClass* Class;                                              // 0x010
};

struct AActor : UObject
{
};

struct FLevelCollection
{
    int32 Type;
};

struct ULevel
{
    uint8 unknown_000[0xc0];
    class UWorld* OwningWorld;                                  // 0x0c0
    uint8 unknown_0c8[0x134];
    uint8 unknown_1fc : 4;
    uint8 IsVisible : 1;                                        // 0x1fc, bit 4; name is a guess
    uint8 unknown_1fc_high : 3;
    uint8 unknown_1fd : 4;
    uint8 IsBeingAdded : 1;                                     // 0x1fd, bit 4; name is a guess
    uint8 unknown_1fd_high : 3;
    uint8 unknown_1fe[0x52];
    FLevelCollection* Collection;                               // 0x250
};

class UWorld
{
public:
    uint8 unknown_000[0x30];
    ULevel* MainLevel;                                          // 0x030
};

struct FObjectEntry
{
    UObject* Object;
    uint32 Flags;                                               // 0x08
    uint8 unknown_0c[0xc];
};

struct FDelegateHandle { uint64 ID; };

enum EActorSearchFlags : int32
{
    NoSearchFlags = 0,
    SkipMarkedObjects = 1,
    SkipByUnknown_1402396a0 = 2,
    OnlyActiveLevels = 4,
};

struct FSearchState;
struct FActorSearch;

extern FObjectEntry** ObjectChunks;
extern int32 ObjectCount;

UClass* sub_1404a5d80();
UClass* GetWorldSettingsClass();
void StepToNextActor(FActorSearch* search);
bool Unknown_1402396a0(const AActor* actor);
ULevel* GetActorLevel(const AActor* actor);
UWorld* GetLevelWorld(const ULevel* level);
FLevelCollection* GetActiveCollection(const UWorld* world);
void Unknown_141766e40(void* object, FDelegateHandle value);
void FMemoryFree(void* memory);

struct FActorList
{
    AActor** Data;
    int32 Num;
    int32 Max;

    __forceinline ~FActorList()
    {
        if (Data)
            FMemoryFree(Data);
    }
};

struct FSearchState
{
    UWorld* World;
    FActorList Actors;                                          // 0x08
    int32 Index;                                                // 0x18
    bool AtEnd;                                                 // 0x1c
    int32 LookedAt;                                             // 0x20
    AActor* Current;                                            // 0x28
    FActorList Spawned;                                         // 0x30
    TSubclassOf<AActor> WantedClass;                            // 0x40
    FDelegateHandle SpawnHandle;                                // 0x48

    FSearchState(UWorld* world, TSubclassOf<AActor> type);
    __forceinline ~FSearchState() { Unknown_141766e40(World, SpawnHandle); }
};

namespace {
struct FOptionalState
{
    // Raw storage, because the state is only constructed by Fill; this object itself starts empty.
    alignas(FSearchState) uint8 Storage[sizeof(FSearchState)];
    bool IsSet;

    __forceinline FOptionalState() : IsSet(false) {}
    __forceinline ~FOptionalState() { Reset(); }

    __forceinline FSearchState* operator->() { return (FSearchState*)Storage; }

    __forceinline void Fill(UWorld* world, TSubclassOf<AActor> type)
    {
        Reset();
        // Constructs the state in place; MSVC accepts a constructor call written like this.
        (*this)->FSearchState::FSearchState(world, type);
        IsSet = true;
    }

    __forceinline void Reset()
    {
        if (IsSet)
        {
            IsSet = false;
            (*this)->FSearchState::~FSearchState();
        }
    }
};
}

// The listed actors come first, then the ones spawned since.
static inline AActor* ActorAt(const FActorList& actors, const FActorList& spawned, int32 index)
{
    AActor* result;
    if (index < actors.Num)
        result = actors.Data[index];
    else
        result = spawned.Data[index - actors.Num];
    return result;
}

static inline bool HasFlag(EActorSearchFlags flags, EActorSearchFlags wanted)
{
    return (flags & wanted) != 0;
}

static inline bool HasBase(const FClassBaseChain& own, const FClassBaseChain& wanted)
{
    return wanted.Depth <= own.Depth && own.Bases[wanted.Depth] == &wanted;
}

static inline bool IsA(const UObject* object, const UClass* type)
{
    const UClass* ownClass = object->Class;
    // Unreal's own IsA states here that both classes exist, so that no null checks are made for the base part.
    __assume(type);
    __assume(ownClass);
    return HasBase(*ownClass, *type);
}

static inline FObjectEntry* FindObjectEntry(int32 index)
{
    const int32 entriesPerChunk = 65536;
    if (index < ObjectCount)
    {
        int32 chunk = index / entriesPerChunk;
        int32 position = index % entriesPerChunk;
        FObjectEntry* entries = ObjectChunks[chunk];
        return entries + position;
    }
    return nullptr;
}

static inline bool IsMarked(const UObject* object)
{
    // NOTE: the game reads the flags even when there is no entry for the index.
    return (FindObjectEntry(object->TableIndex)->Flags & (1 << 29)) != 0;
}

static inline bool ActorPasses(EActorSearchFlags flags, const AActor* actor)
{
    if (HasFlag(flags, SkipMarkedObjects) && IsMarked(actor))
        return false;
    if (HasFlag(flags, SkipByUnknown_1402396a0) && !Unknown_1402396a0(actor))
        return false;
    return true;
}

static inline bool LevelPasses(EActorSearchFlags flags, const ULevel* level)
{
    if (HasFlag(flags, OnlyActiveLevels))
    {
        const bool shown = level->IsVisible || level->IsBeingAdded;
        const FLevelCollection* collection = level->Collection;
        const FLevelCollection* active = level->OwningWorld ? GetActiveCollection(level->OwningWorld) : nullptr;
        const bool inActiveCollection = !active || collection == active;
        const bool inSharedCollection = !collection || collection->Type == 2;
        const bool inUse = inActiveCollection || inSharedCollection;
        return shown && inUse;
    }
    return true;
}

namespace {
struct FActorSearchBase
{
    EActorSearchFlags Flags;
    FOptionalState State;                                       // 0x08

    __forceinline FActorSearchBase(EActorSearchFlags flags, UWorld* world, TSubclassOf<AActor> type) : Flags(flags)
    {
        State.Fill(world, type);
    }

    __forceinline explicit operator bool() { return !State->AtEnd; }
    __forceinline AActor* operator*() { return State->Current; }

    __forceinline void Advance()
    {
        const FActorList& actors = State->Actors;
        const FActorList& spawned = State->Spawned;
        const UWorld* world = State->World;
        for (int32 index = State->Index + 1; index < actors.Num + spawned.Num; ++index)
        {
            AActor* actor = ActorAt(actors, spawned, index);
            ++State->LookedAt;

            const ULevel* level = actor ? GetActorLevel(actor) : nullptr;
            if (level && ActorPasses(Flags, actor) && LevelPasses(Flags, level) && GetLevelWorld(level) == world
                && (GetActorLevel(actor) == world->MainLevel || !IsA(actor, GetWorldSettingsClass())))
            {
                State->Current = actor;
                State->Index = index;
                return;
            }
        }
        State->Current = nullptr;
        State->AtEnd = true;
    }
};
}

struct FActorSearch : FActorSearchBase
{
    __forceinline FActorSearch(UWorld* world, TSubclassOf<AActor> type)
        : FActorSearchBase(NoSearchFlags, world, type)
    {
        StepToNextActor(this);
    }
};

#include "types/FSetBitIterator.h"

UClass* BU_ManagerActorStaticClass();
bool Unknown_14045d2b0(AActor* actor);
void Unknown_14045dc10(void* search, UWorld* world, UClass* type, EActorSearchFlags flags);
void Unknown_140465bc0(void* search);
void Unknown_14045dca0(FAllocationBits* bits, int32 a, int32 b);
UClass* sub_1404afb70();
bool Unknown_14045d350(AActor* actor);
FString* FNameToString(const FName* name, FString* outString);
void Unknown_14045c370(void* map, const FString* key, const void* value, int32 flags);
void FreeStringIntMap(void* map, int32 slack);

UClass* sub_1404abc60();
void sub_140466f80(void* map, const void* data);
uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
uint32 FindFirstSetBit(FSetBitIterator* it);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);
extern wchar_t EmptyString[];

static __forceinline const int32* GetAllocation(const FSetHashBuckets& hash)
{
    uint64 data = (uint64)hash.Secondary;
    return (const int32*)(data | (-(int64)!data & (uint64)&hash.Inline));
}

static inline int32 FindStringId(const FStringIntMap& map, const FString& key)
{
    if (map.Sparse.Elements.Num - map.Sparse.NumFreeIndices < 1)
        return -1;
    const wchar_t* text = key.Text.Num ? key.Text.Data : EmptyString;
    uint32 hash = StrihashDeprecated(text);
    for (int32 id = GetAllocation(map.Hash)[hash & ((uint64)map.HashSize - 1)];
         id != -1; id = map.Sparse.Elements.Data[id].HashNextId)
    {
        const FString& other = map.Sparse.Elements.Data[id].Key;
        const wchar_t* candidate = other.Text.Num ? other.Text.Data : EmptyString;
        if (FCString_Stricmp(candidate, text) == 0)
            return id;
    }
    return -1;
}

static __forceinline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = BitWords(flags);
    int32 num = flags.NumBits;
    int32 lastWord = (num - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = num;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static inline void CopyString(FString& dst, const FStringIntEntry& entry, int32 num)
{
    if (num)
    {
        int32 oldMax = dst.Text.Max;
        dst.Text.Num = num;
        FStringResize(&dst.Text, num, oldMax);
        FMemoryMove(dst.Text.Data, entry.Key.Text.Data, (uint64)num + (uint64)num);
    }
    else
    {
        dst.Text.Data = nullptr;
        dst.Text.Num = 0;
        dst.Text.Max = 0;
    }
}

namespace {
struct FReusableSearch
{
    EActorSearchFlags Flags;
    alignas(FSearchState) uint8 Storage[sizeof(FSearchState)]; // 0x08

    __forceinline FSearchState* operator->() { return (FSearchState*)Storage; }
    __forceinline void Init(UWorld* world, UClass* type, EActorSearchFlags flags)
    {
        Unknown_14045dc10(this, world, type, flags);
    }
    __forceinline void Release() { Unknown_140465bc0(Storage); }
    __forceinline explicit operator bool() { return !(*this)->AtEnd; }
    __forceinline AActor* operator*() { return (*this)->Current; }
    __forceinline void Advance() { StepToNextActor((FActorSearch*)this); }
};
}

struct FLoadBounds
{
    double MinX;
    double MinY;
    double MinZ;
    double MaxX;
    double MaxY;
    double MaxZ;
};

struct FLoadCacheData
{
    uint16 Flag;
    uint8 Pad02[2];
    int32 Count;
    TArray<void*> Items;
    uint64 Pad18;
    FLoadBounds Bounds;
};

static_assert(sizeof(FLoadCacheData) == 0x50, "layout");

void* FMemory_Malloc(uint64 size, uint32 alignment);
void Unknown_1402ff420(TArray<void*>* arr, int32 prevNum);
void Unknown_140468960(void* cache, void* item);
bool sub_140471140(void* cache);
void sub_14047e8d0(void* group, const AActor* actor);
void ResetNextSingletonGlobal();
bool sub_140471b30(void* obj);
TSubclassOf<AActor> Unknown_14189e9c0();
TSubclassOf<AActor> Unknown_141774da0();
void sub_1404748d0(void* map, int32 slack);

// Inlined form of Unknown_140468960 used on the load cache.
static inline void AddToCache(FLoadCacheData* cache, void* item)
{
    TArray<void*>* items = &cache->Items;
    const int32 oldNum = items->Num;
    if (++items->Num > items->Max)
        Unknown_1402ff420(items, oldNum);
    items->Data[oldNum] = item;
    ++cache->Count;
}

static inline FLoadCacheData* CreateLoadCache()
{
    FLoadCacheData* cache = (FLoadCacheData*)FMemory_Malloc(0x300, 0);
    if (cache)
    {
        cache->Items.Data = nullptr;
        cache->Items.Num = 0;
        cache->Items.Max = 0;
        FLoadBounds bounds;
        bounds.MinX = 1000000.0;
        bounds.MinY = 1000000.0;
        bounds.MinZ = 1000000.0;
        bounds.MaxX = -1000000.0;
        bounds.MaxY = -1000000.0;
        bounds.MaxZ = -1000000.0;
        cache->Bounds = bounds;
        cache->Count = 0;
        cache->Flag = 0;
        return cache;
    }
    return nullptr;
}

static inline void InitGridSlice(FLoadCacheData* slice, FLoadCacheData* source)
{
    *(void**)((uint8*)slice + 0x18) = source;
    slice->Bounds = source->Bounds;
}

void UNextSingleton::ReasearchForStaticMeshes()
{
    if (*(uint8*)loadCachePtr != 0)
        return;

    InitSystemsActors();
    UClass* firstClass = BU_ManagerActorStaticClass();

    FReusableSearch search;
    search.Init((UWorld*)loadData_0e0, firstClass, NoSearchFlags);
    while (search)
    {
        AActor* actor = Unknown_14045d2b0(*search) ? *search : nullptr;
        auto upgrade = (ABU_UpgradeLineActor*)actor;
        if (upgrade && upgrade->SaveSpace.Num >= 1)
        {
            auto* line = (ABU_UpgradeLineActor**)upgrade->SaveSpace.Data;
            auto* end = line + upgrade->SaveSpace.Num;
            while (line != end)
            {
                (*line)->RefreshDetailsAfterLoad();
                ++line;
            }
        }
        search.Advance();
    }
    search.Release();

    FStringIntMap nameMap = {};
    Unknown_14045dca0(&nameMap.Sparse.Flags, 0, 0);
    nameMap.Sparse.FirstFreeIndex = -1;
    nameMap.Sparse.NumFreeIndices = 0;
    nameMap.Hash.Secondary = nullptr;
    nameMap.HashSize = 0;

    search.Init((UWorld*)loadData_0e0, sub_1404afb70(), NoSearchFlags);
    while (search)
    {
        AActor* actor = *search;
        if (!(actor && Unknown_14045d350(actor)))
            actor = nullptr;
        AActor* value = actor;
        FName name = *(FName*)((uint8*)actor + 0x18);
        FString text;
        FNameToString(&name, &text);
        Unknown_14045c370(&nameMap, &text, &value, 0);
        if (text.Text.Data)
            FMemoryFree(text.Text.Data);
        search.Advance();
    }
    search.Release();

    bool handled = false;
    TSManager = nullptr;
    void* manager = nullptr;
    search.Init((UWorld*)loadData_0e0, sub_1404abc60(), NoSearchFlags);
    while (search)
    {
        AActor* actor = *search;
        if (handled)
        {
            search.Advance();
            continue;
        }
        void* cast = actor && IsA((const UObject*)actor, sub_1404abc60()) ? actor : nullptr;
        if (cast)
        {
            manager = cast;
            ((class ATS_Manager*)manager)->CalcNextIndexBasedOnIndex();
            FStringIntMap actorMap = {};
            Unknown_14045dca0(&actorMap.Sparse.Flags, 0, 0);
            actorMap.Sparse.FirstFreeIndex = -1;
            sub_140466f80(&actorMap, (uint8*)manager + 0x328);
            if (actorMap.Sparse.Elements.Num - actorMap.Sparse.NumFreeIndices >= 1)
            {
                FSetBitIterator bit = MakeBitIterator(actorMap.Sparse.Flags, 0);
                FSetBitIterator end = MakeBitIterator(actorMap.Sparse.Flags, actorMap.Sparse.Flags.NumBits);
                for (; !(bit.CurrentBitIndex == end.CurrentBitIndex && bit.Array == end.Array);
                     bit.UnvisitedBitMask &= ~bit.Mask, FindFirstSetBit(&bit))
                {
                    const FStringIntEntry& entry = actorMap.Sparse.Elements.Data[bit.CurrentBitIndex];
                    FString text;
                    CopyString(text, entry, entry.Key.Text.Num);
                    int32 nameId = FindStringId(nameMap, text);
                    if (nameId != -1)
                    {
                        auto* entrance = (ATS_TunnelEntrence*)nameMap.Sparse.Elements.Data[nameId].Value;
                        // NOTE: the game assumes the name is in the map and writes even on a miss.
                        entrance->StartGameManaged = true;
                        entrance->ManagerIndex = entry.Value;
                    }
                    if (text.Text.Data)
                        FMemoryFree(text.Text.Data);
                }
            }
            handled = true;
            if (TSManager == nullptr)
                TSManager = (class ATS_Manager*)manager;
            if (actorMap.Hash.Secondary)
                FMemoryFree(actorMap.Hash.Secondary);
            FreeStringIntMap(&actorMap, 0);
            if (actorMap.Sparse.Flags.SecondaryData)
                FMemoryFree(actorMap.Sparse.Flags.SecondaryData);
            if (actorMap.Sparse.Elements.Data)
                FMemoryFree(actorMap.Sparse.Elements.Data);
        }
        search.Advance();
    }
    search.Release();

    if (handled)
    {
        if (nameMap.Sparse.Elements.Num - nameMap.Sparse.NumFreeIndices >= 1)
        {
            FSetBitIterator bit = MakeBitIterator(nameMap.Sparse.Flags, 0);
            FSetBitIterator end = MakeBitIterator(nameMap.Sparse.Flags, nameMap.Sparse.Flags.NumBits);
            for (; !(bit.CurrentBitIndex == end.CurrentBitIndex && bit.Array == end.Array);
                 bit.UnvisitedBitMask &= ~bit.Mask, FindFirstSetBit(&bit))
            {
                ATS_TunnelEntrence*& entrance = *(ATS_TunnelEntrence**)&nameMap.Sparse.Elements.Data[bit.CurrentBitIndex].Value;
                if (entrance->UserTunnel && !entrance->StartGameManaged)
                    ((class ATS_Manager*)manager)->RegisterOnLoadTunnel(entrance);
            }
        }
        ((class ATS_Manager*)manager)->ValidateIndex();
        ((class ATS_Manager*)manager)->InstanceReady = true;
    }

    // From here on the four systems-actor groups are distributed over load-cache / grid objects.
    // UNextSingleton.h cannot be edited here: fields 0x70..0x93 and 0x98..0xab are
    // in its unknown_ blocks, so these pointers are addressed directly on `this`.
    uint8* selfBytes = (uint8*)this;

    // 0x952..0xb64: collect static meshes (class from 0x14189e9c0) into the first two groups.
    {
        FActorSearch search((UWorld*)loadData_0e0, Unknown_14189e9c0());
        for (; search; search.Advance())
        {
            AActor* actor = *search;
            sub_14047e8d0(systemsActors_040, actor);
            sub_14047e8d0(systemsActors_048, actor);
        }
    }

    // 0xb97..0xdc1: collect the remaining actors (class from 0x141774da0) into the other two groups.
    {
        FActorSearch search((UWorld*)loadData_0e0, Unknown_141774da0());
        for (; search; search.Advance())
        {
            AActor* actor = *search;
            sub_14047e8d0(systemsActors_050, actor);
            sub_14047e8d0(systemsActors_058, actor);
        }
    }

    // 0xdfc..0xeb9: put all four groups into the load cache and build the first grid.
    FLoadCacheData* cache = (FLoadCacheData*)loadCachePtr;
    AddToCache(cache, systemsActors_040);
    AddToCache(cache, systemsActors_048);
    AddToCache(cache, systemsActors_050);
    AddToCache(cache, systemsActors_058);
    gridReady = sub_140471140(cache) != false;

    if (gridReady)
    {
        // 0xed5..0x107b: four more 0x300-byte cache objects, one per group.
        FLoadCacheData* slice0 = CreateLoadCache();
        *(FLoadCacheData**)(selfBytes + 0x70) = slice0;
        FLoadCacheData* slice1 = CreateLoadCache();
        *(FLoadCacheData**)(selfBytes + 0x78) = slice1;
        FLoadCacheData* slice2 = CreateLoadCache();
        *(FLoadCacheData**)(selfBytes + 0x80) = slice2;
        FLoadCacheData* slice3 = CreateLoadCache();
        *(FLoadCacheData**)(selfBytes + 0x88) = slice3;

        // 0x107b..0x1178: clone bounds from the load cache and add each group to its slice.
        InitGridSlice(slice0, cache);
        InitGridSlice(slice1, cache);
        InitGridSlice(slice2, cache);
        InitGridSlice(slice3, cache);
        Unknown_140468960(slice0, systemsActors_040);
        Unknown_140468960(slice1, systemsActors_048);
        Unknown_140468960(slice2, systemsActors_050);
        Unknown_140468960(slice3, systemsActors_058);

        // 0x11b2..0x11fd: record whether each slice built a grid.
        uint8* state = (uint8*)&loadState_090;
        state[0] = sub_140471140(slice0) != false;
        state[1] = sub_140471140(slice1) != false;
        state[2] = sub_140471140(slice2) != false;
        state[3] = sub_140471140(slice3) != false;

        if (IsGridOperational())
        {
            // 0x1235..0x127c: allocate the 0x48-byte and 0x2a8-byte runtime state.
            void* runtime = nullptr;
            if (void* mem = FMemory_Malloc(0x48, 0))
            {
                *(int32*)((uint8*)mem + 0x18) = 9;
                void* inner = FMemory_Malloc(0x2a8, 0);
                *(void**)((uint8*)mem + 0x28) = inner;
                *(void**)inner = mem;
                ResetNextSingletonGlobal();
                *(int32*)((uint8*)mem + 0x30) = 0;
                runtime = mem;
            }
            *(void**)(selfBytes + 0x98) = runtime;
            *(void**)((uint8*)runtime + 0x20) = this;
            loadFlag_0aa = true;

            // 0x1284..0x12dd: auxiliary 0x20-byte object and the slice references.
            void* aux = FMemory_Malloc(0x20, 0);
            *(void**)(selfBytes + 0xa0) = aux;
            *(void**)((uint8*)aux + 0x18) = this;
            loadFlag_0a8 = true;
            *(void**)((uint8*)runtime + 0x00) = slice2;
            *(void**)((uint8*)runtime + 0x08) = slice3;
            *(void**)((uint8*)runtime + 0x10) = slice1;
            selfBytes[0xab] = sub_140471b30(runtime) != false;
        }
    }

    // 0x12e4..0x133e: free the name map built earlier.
    if (nameMap.Hash.Secondary)
        FMemoryFree(nameMap.Hash.Secondary);
    sub_1404748d0(&nameMap, 0);
    if (nameMap.Sparse.Flags.SecondaryData)
        FMemoryFree(nameMap.Sparse.Flags.SecondaryData);
    if (nameMap.Sparse.Elements.Data)
        FMemoryFree(nameMap.Sparse.Elements.Data);
}
