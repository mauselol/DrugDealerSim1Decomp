// address: 0x1404871b0
// name: UNextSingleton::ReassignWorld
// attempt: 103 of 2215 bytes right, 184 of 582 instructions match
// uses: ??0FSearchState@@QEAA@PEAVUWorld@@U?$TSubclassOf@UAActor@@@@@Z = 0x1402e0ad0
// uses: StepToNextActor = 0x1402e14f0
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_14027e480 = 0x14027e480
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: Unknown_14045dd40 = 0x14045dd40
// uses: Unknown_140465a60 = 0x140465a60
// uses: sub_1404a5d80 = 0x1404a5d80
// uses: sub_1404b0730 = 0x1404b0730
// uses: FMemoryFree = 0x1404ec100
// uses: GetLevelWorld = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: GetActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: GetWorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: GEngine = 0x142fdd7b0
#include "types/UNextSingleton.h"
#include "types/ANextSingletonWorldHelper.h"
// uses: FMemoryFree = 0x1404ec100
// uses: GetLevelWorld = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: GetActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: GetWorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: GEngine = 0x142fdd7b0
#include "types/ANextSingletonWorldHelper.h"
#include "types/UNextSingleton.h"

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

struct FActorArray;
void Unknown_1402ff420(void* arr, int32 prevNum);

struct FActorArray
{
    AActor** Data;
    int32 Num;
    int32 Max;

    __forceinline FActorArray() : Data(nullptr), Num(0), Max(0) {}
    __forceinline ~FActorArray()
    {
        if (Data)
            FMemoryFree(Data);
    }
    __forceinline AActor* operator[](int32 index) const { return Data[index]; }
};

static inline int32 AddUninitialized(FActorArray& arr, int32 count = 1)
{
    const int32 oldNum = arr.Num;
    if ((arr.Num += count) > arr.Max)
        Unknown_1402ff420(&arr, oldNum);
    return oldNum;
}

static inline int32 Add(FActorArray& arr, AActor* actor)
{
    const int32 index = AddUninitialized(arr, 1);
    arr.Data[index] = actor;
    return index;
}

struct FSearchState
{
    UWorld* World;
    FActorArray Actors;                                          // 0x08
    int32 Index;                                                // 0x18
    bool AtEnd;                                                 // 0x1c
    int32 LookedAt;                                             // 0x20
    AActor* Current;                                            // 0x28
    FActorArray Spawned;                                         // 0x30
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
static inline AActor* ActorAt(const FActorArray& actors, const FActorArray& spawned, int32 index)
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
        const FActorArray& spawned = State->Spawned;
        const FActorArray& actors = State->Actors;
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

struct WorldContext { uint8 unknown[0x290]; UWorld* World; };
struct FEngineBase { uint8 unknown[0xbc8]; TArray<WorldContext*> Contexts; };
extern FEngineBase* GEngine;

UClass* sub_1404b0730();
UClass* sub_1404a5d80();
void TArrayFloatResizeGrow(void* arr, int32 prevNum);
void Unknown_14027e480(void* arr, int32 prevNum);
void Unknown_14045dd40(TArray<WorldContext*>*, const TArray<WorldContext*>&);
void Unknown_140465a60(void*);

static __forceinline void AddInt(TArray<int32>& list, int32 value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

static __forceinline void AddBool(TArray<bool>& list, bool value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        Unknown_14027e480(&list, index);
    list.Data[index] = value;
}

template <class T> static __forceinline void ResetArray(TArray<T>& list)
{
    TArray<T> empty = { nullptr, 0, 0 };
    if (&list != &empty)
    {
        if (list.Data)
            FMemoryFree(list.Data);
        list.Data = nullptr;
        list.Num = 0;
        list.Max = 0;
    }
}

void UNextSingleton::ReassignWorld()
{
    worldAssigned = false;

    TArray<WorldContext*> contexts;
    Unknown_14045dd40(&contexts, GEngine->Contexts);

    ResetArray(HelpersList);
    ResetArray(MasterHelpers);
    ResetArray(WTACCounts);

    if (contexts.Num > 0)
    {
        bool anyMaster = false;
        bool anyHelper = false;

        for (int32 i = 0; i < contexts.Num; ++i)
        {
            UWorld* world = contexts.Data[i]->World;

            FActorArray wtacActors;
            {
                TSubclassOf<AActor> type = {sub_1404b0730()};
                FActorSearch search(world, type);
                while (search)
                {
                    auto actor = *search;
                    Add(wtacActors, actor);
                    search.Advance();
                }
            }
            AddInt(WTACCounts, wtacActors.Num);

            FActorArray helperActors;
            {
                TSubclassOf<AActor> type = {sub_1404a5d80()};
                FActorSearch search(world, type);
                while (search)
                {
                    auto actor = *search;
                    Add(helperActors, actor);
                    search.Advance();
                }
            }

            bool hasHelper = false;
            bool hasMaster = false;
            if (helperActors.Num > 0)
            {
                hasHelper = true;
                anyHelper = true;
                for (int32 j = 0; j < helperActors.Num; ++j)
                {
                    AActor* actor = helperActors.Data[j];
                    auto helper = actor && IsA(actor, sub_1404a5d80()) ? (ANextSingletonWorldHelper*)actor : nullptr;
                    if (helper->MasterWorld == true)
                    {
                        hasMaster = true;
                        anyMaster = true;
                    }
                }
            }
            AddBool(HelpersList, hasHelper);
            AddBool(MasterHelpers, hasMaster);

        }

        if (anyMaster == true)
        {
            for (int32 n = contexts.Num; n > 0; --n)
            {
                int32 i = n - 1;
                if (MasterHelpers.Data[i] == true)
                {
                    loadData_0e0 = contexts.Data[i]->World;
                    worldAssigned = true;
                }
            }
        }
        else if (anyHelper == true)
        {
            for (int32 n = contexts.Num; n > 0; --n)
            {
                int32 i = n - 1;
                if (HelpersList.Data[i] == true)
                {
                    loadData_0e0 = contexts.Data[i]->World;
                    worldAssigned = true;
                }
            }
        }
    }

    Unknown_140465a60(&contexts);
}
