// address: 0x1404871b0
// name: UNextSingleton::ReassignWorld
// body: Unknown_1402ff420 = 0x1402ff420
// body: ??0FWorldContexts@@QEAA@AEBU0@@Z = 0x14045dd40
// body: Unknown_140465a60 = 0x140465a60
// body: Unknown_14027ef60 = 0x14027ef60
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_140246960 = 0x140246960
// uses: Unknown_140251650 = 0x140251650
// uses: Unknown_14027e480 = 0x14027e480
// uses: ??0FSearchState@@QEAA@PEAVUWorld@@U?$TSubclassOf@UAActor@@@@@Z = 0x1402e0ad0
// uses: StepToNextActor = 0x1402e14f0
// uses: ??0FWorldContext@@QEAA@AEBU0@@Z = 0x140463850
// uses: Unknown_1404658f0 = 0x1404658f0
// uses: sub_1404a5d80 = 0x1404a5d80
// uses: sub_1404b0730 = 0x1404b0730
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Malloc = 0x1404f6660
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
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

UClass* GetWorldSettingsClass();
void StepToNextActor(FActorSearch* search);
bool Unknown_1402396a0(const AActor* actor);
ULevel* GetActorLevel(const AActor* actor);
UWorld* GetLevelWorld(const ULevel* level);
FLevelCollection* GetActiveCollection(const UWorld* world);
void Unknown_141766e40(void* object, FDelegateHandle value);
void FMemoryFree(void* memory);

template <class T> struct TOwnedArray : TArray<T>
{
    __forceinline TOwnedArray() { this->Data = nullptr; this->Num = 0; this->Max = 0; }
    __forceinline ~TOwnedArray()
    {
        if (this->Data)
            FMemoryFree(this->Data);
    }
};
typedef TOwnedArray<AActor*> FActorList;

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
    if (index < actors.Num)
        return actors.Data[index];
    return spawned.Data[index - actors.Num];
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

void TArrayFloatResizeGrow(void* arr, int32 prevNum);
void Unknown_14027e480(void* arr, int32 prevNum);
uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);
void* FMemory_Malloc(uint64 size, uint32 alignment);

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (uint64)newMax * sizeof(void*), 0);
}

// Callers pass the old count too; it is not used here.
static __declspec(noinline) void Unknown_1402ff420(void* list, int32 prevNum)
{
    TArray<void*>* arr = (TArray<void*>*)list;
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint64)num > grow)
        grow = num + 3 * (uint64)num / 8 + 16;
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(void*), 0) / sizeof(void*));
    if (num > newMax)
        newMax = 0x7fffffff;
    arr->Max = newMax;
    Reallocate(*(void**)&arr->Data, newMax);
}

namespace {
__forceinline void ResizeGrow(TArray<bool>& list, int32 oldNum) { Unknown_14027e480(&list, oldNum); }
__forceinline void ResizeGrow(TArray<int32>& list, int32 oldNum) { TArrayFloatResizeGrow(&list, oldNum); }
__forceinline void ResizeGrow(TArray<AActor*>& list, int32 oldNum) { Unknown_1402ff420(&list, oldNum); }

template <class T> __forceinline void Add(TArray<T>& list, const T& item)
{
    const int32 oldNum = list.Num;
    if (++list.Num > list.Max)
        ResizeGrow(list, oldNum);
    list.Data[oldNum] = item;
}

// Takes over the memory of `other`, as `list = TArray<T>()` would.
template <class T> __forceinline void MoveAssign(TArray<T>& list, TArray<T>& other)
{
    if (&list != &other)
    {
        if (list.Data) FMemoryFree(list.Data);
        list.Data = other.Data;
        other.Data = nullptr;
        list.Num = other.Num;
        list.Max = other.Max;
        other.Num = 0;
        other.Max = 0;
    }
}
template <class T> __forceinline void Empty(TArray<T>& list)
{
    TOwnedArray<T> empty;
    MoveAssign(list, empty);
}
}

UClass* sub_1404b0730();
UClass* sub_1404a5d80();

void Unknown_140246960(void* list, int32 prevNum);   // declared only: no body that matches is known

struct FWorldContext
{
    uint8 unknown_000[0x290];
    UWorld* ThisCurrentWorld;                                   // 0x290

    FWorldContext(const FWorldContext& other);
    static __forceinline void* operator new(size_t size) throw() { return FMemory_Malloc(size, 0); }
};

struct FElem38;
void Unknown_1404658f0(TArray<FElem38>* arr);
void Unknown_140251650(void* ptr);
static __declspec(noinline) void Unknown_14027ef60(void* list, int32 count)
{
    TArray<void*>* arr = (TArray<void*>*)list;
    if (count != 0)
    {
        int32 newMax = (int32)(FMemory_QuantizeSize((uint64)count * sizeof(void*), 0) / sizeof(void*));
        if (count > newMax)
            newMax = 0x7fffffff;
        count = newMax;
    }
    if (count != arr->Max)
    {
        arr->Max = count;
        Reallocate(*(void**)&arr->Data, count);
    }
}

static __declspec(noinline) void Unknown_140465a60(void* self)
{
    uint8* p = (uint8*)self;
    int32 count = *(int32*)(p + 8);
    uint8** data = *(uint8***)p;
    if (count)
    {
        do
        {
            uint8* e = *data;
            if (*(void**)(e + 0x280)) FMemoryFree(*(void**)(e + 0x280));
            if (*(void**)(e + 0x260)) FMemoryFree(*(void**)(e + 0x260));
            if (*(void**)(e + 0x248)) FMemoryFree(*(void**)(e + 0x248));
            if (*(void**)(e + 0x228)) FMemoryFree(*(void**)(e + 0x228));
            if (*(void**)(e + 0x218)) FMemoryFree(*(void**)(e + 0x218));
            if (*(void**)(e + 0x200)) FMemoryFree(*(void**)(e + 0x200));
            if (*(void**)(e + 0x1f0)) FMemoryFree(*(void**)(e + 0x1f0));
            if (*(void**)(e + 0x1e0)) FMemoryFree(*(void**)(e + 0x1e0));
            Unknown_1404658f0((TArray<FElem38>*)(e + 0x1d0));
            Unknown_140251650(e + 0x158);
            Unknown_140251650(e + 0xe8);
            if (*(void**)(e + 0xd0)) FMemoryFree(*(void**)(e + 0xd0));
            Unknown_140251650(e + 0x10);
            FMemoryFree(*data);
            ++data;
            --count;
        } while (count);
    }
    *(int32*)(p + 8) = 0;
    if (*(int32*)(p + 0xc))
        Unknown_14027ef60(p, 0);
    if (*(void**)p) FMemoryFree(*(void**)p);
}

struct FContextIterator
{
    FWorldContext* const* Item;
    __forceinline FContextIterator(FWorldContext* const* item) : Item(item) {}
    __forceinline const FWorldContext& operator*() const { return **Item; }
    __forceinline FContextIterator& operator++() { ++Item; return *this; }
    __forceinline bool operator!=(const FContextIterator& other) const { return Item != other.Item; }
};

struct FContextArray : TArray<FWorldContext*>
{
    __forceinline FContextArray() { Data = nullptr; Num = 0; Max = 0; }
    __forceinline void Add(FWorldContext* item)
    {
        const int32 index = Num;
        if (++Num > Max)
            Unknown_140246960(this, index);
        Data[index] = item;
    }
};

// The deep copy of the engine's list of world contexts.
struct FWorldContexts : FContextArray
{
    __declspec(noinline) FWorldContexts(const FWorldContexts& other);
    __forceinline ~FWorldContexts() { Unknown_140465a60(this); }
};

static __forceinline FContextIterator begin(const FWorldContexts& list) { return FContextIterator(list.Data); }
static __forceinline FContextIterator end(const FWorldContexts& list) { return FContextIterator(list.Data + list.Num); }

FWorldContexts::FWorldContexts(const FWorldContexts& other)
{
    for (const FWorldContext& context : other)
        Add(new FWorldContext(context));
}

struct FEngineBase
{
    uint8 unknown_000[0xbc8];
    FWorldContexts WorldList;                                   // 0xbc8
};
extern FEngineBase* GEngine;

static __forceinline ANextSingletonWorldHelper* CastHelper(AActor* actor)
{
    if (actor && IsA(actor, sub_1404a5d80()))
        return (ANextSingletonWorldHelper*)actor;
    return nullptr;
}

void UNextSingleton::ReassignWorld()
{
    worldAssigned = false;
    FWorldContexts contexts(GEngine->WorldList);
    Empty(HelpersList);
    Empty(MasterHelpers);
    Empty(WTACCounts);

    if (contexts.Num > 0)
    {
        bool anyHelper = false;
        bool anyMaster = false;

        for (int32 i = 0; i < contexts.Num; ++i)
        {
            UWorld* world = contexts.Data[i]->ThisCurrentWorld;

            FActorList wtacActors;
            for (FActorSearch search(world, {sub_1404b0730()}); search; search.Advance())
                Add(wtacActors, *search);
            Add(WTACCounts, wtacActors.Num);

            bool hasHelper = false;
            bool hasMaster = false;
            FActorList helperActors;
            for (FActorSearch search(world, {sub_1404a5d80()}); search; search.Advance())
                Add(helperActors, *search);

            if (helperActors.Num >= 1)
            {
                hasHelper = true;
                anyHelper = true;
                for (int32 j = helperActors.Num; j >= 1; --j)
                {
                    // NOTE: the game does not test the result of the cast.
                    if (CastHelper(helperActors.Data[helperActors.Num - j])->MasterWorld == true)
                    {
                        hasMaster = true;
                        anyMaster = true;
                    }
                }
            }
            Add(HelpersList, hasHelper);
            Add(MasterHelpers, hasMaster);
        }

        if (anyMaster == true)
        {
            const int32 count = contexts.Num;
            for (int32 i = 0; i < count; ++i)
            {
                if (MasterHelpers.Data[count - i - 1] == true)
                {
                    loadData_0e0 = contexts.Data[count - i - 1]->ThisCurrentWorld;
                    worldAssigned = true;
                }
            }
        }
        else if (anyHelper == true)
        {
            const int32 count = contexts.Num;
            for (int32 i = 0; i < count; ++i)
            {
                if (HelpersList.Data[count - i - 1] == true)
                {
                    loadData_0e0 = contexts.Data[count - i - 1]->ThisCurrentWorld;
                    worldAssigned = true;
                }
            }
        }
    }
}
