// address: 0x14048a800
// name: UNextSingleton::ResearchWorld
// attempt: 115 of 2108 bytes right, 283 of 532 instructions match
// uses: ??0FSearchState@@QEAA@PEAVUWorld@@U?$TSubclassOf@UAActor@@@@@Z = 0x1402e0ad0
// uses: StepToNextActor = 0x1402e14f0
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: ASubstancesAndEffects::MergeWithWorld = 0x1404807f0
// uses: sub_1404a5940 = 0x1404a5940
// uses: sub_1404b0730 = 0x1404b0730
// uses: FMemoryFree = 0x1404ec100
// uses: QuatRotator = 0x1405533d0
// uses: GetLevelWorld = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: SpawnActor = 0x141444250
// uses: ??0FActorSpawnParameters@@QEAA@XZ = 0x141752890
// uses: GetActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: GetWorldSettingsClass = 0x1418aeb10
// uses: ZeroVector = 0x142ddaac0
// uses: ZeroRotator = 0x142ddaad0
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
#include "types/UNextSingleton.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AWorldTimeAndConditions.h"
#include <intrin.h>

struct FClassBaseChain
{
    FClassBaseChain** Bases;
    int32 Depth;
};

struct FClassFields
{
    uint8 unknown_000[0x88];
};

class UClass : public FClassFields, public FClassBaseChain      // chain at 0x088
{
};

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 TableIndex;                                           // 0x00c
    UClass* Class;                                              // 0x010
};

struct AActor : FUObjectBase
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
    uint8 unknown_1fc_bit4 : 1;
    uint8 unknown_1fc_high : 3;
    uint8 unknown_1fd : 4;
    uint8 unknown_1fd_bit4 : 1;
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
    FUObjectBase* Object;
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

struct FActorArray;
void Unknown_1402ff420(FActorArray* arr, int32 prevNum);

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
};

static __forceinline void Add(FActorArray& actors, AActor* actor)
{
    const int32 index = actors.Num++;
    if (actors.Num > actors.Max)
        Unknown_1402ff420(&actors, index);
    actors.Data[index] = actor;
}

struct FSearchState
{
    UWorld* World;
    FActorArray Actors;                                         // 0x08
    int32 Index;                                                // 0x18
    bool AtEnd;                                                 // 0x1c
    int32 LookedAt;                                             // 0x20
    AActor* Current;                                            // 0x28
    FActorArray Spawned;                                        // 0x30
    TSubclassOf<AActor> WantedClass;                            // 0x40
    FDelegateHandle SpawnHandle;                                // 0x48

    FSearchState(UWorld* world, TSubclassOf<AActor> type);
    __forceinline ~FSearchState() { Unknown_141766e40(World, SpawnHandle); }
};

namespace {
struct FOptionalState
{
    // TOptional owns the state only between Fill and Reset.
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

static inline bool IsA(const FUObjectBase* object, const UClass* type)
{
    const UClass* ownClass = object->Class;
    // IsA requires both classes to exist, as in the other actor searches.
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

static inline bool IsMarked(const FUObjectBase* object)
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
        const bool levelFlag = level->unknown_1fc_bit4 || level->unknown_1fd_bit4;
        const FLevelCollection* collection = level->Collection;
        const FLevelCollection* active = level->OwningWorld ? GetActiveCollection(level->OwningWorld) : nullptr;
        const bool inActiveCollection = !active || collection == active;
        const bool inSharedCollection = !collection || collection->Type == 2;
        const bool inUse = inActiveCollection || inSharedCollection;
        return levelFlag && inUse;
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
        const FActorArray& actors = State->Actors;
        const FActorArray& spawned = State->Spawned;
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

static __forceinline int32 CollectActors(UWorld* world, TSubclassOf<AActor> type, FActorArray& actors)
{
    FActorSearch search(world, type);
    while (search)
    {
        AActor* actor = *search;
        const int32 index = actors.Num++;
        if (actors.Num > actors.Max)
            Unknown_1402ff420(&actors, index);
        actors.Data[index] = actor;
        search.Advance();
    }
    return actors.Num;
}

UClass* sub_1404b0730();
UClass* sub_1404a5940();

extern FVector ZeroVector;

struct FActorSpawnParameters
{
    FName Name;
    void* Template;
    void* Owner;
    void* Instigator;
    void* OverrideLevel;
    uint8 SpawnCollisionHandlingOverride;
    uint16 Flags;
    uint32 ObjectFlags;

    FActorSpawnParameters();
};

namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
};
}

struct FRotatorValue
{
    float Pitch, Yaw, Roll;
    __forceinline FRotatorValue() {}
};

extern FRotatorValue ZeroRotator;

struct alignas(16) FQuat
{
    float X, Y, Z, W;
};

struct FRotationConversionCache
{
    FQuat CachedRotation;                                       // 0x1c0
    FRotatorValue CachedRotator;                                // 0x1d0
};

class USceneComponent
{
public:
    uint8 unknown_000[0x180];
    FQuat Rotation;                                             // 0x180
    float Translation[4];                                      // 0x190
    uint8 unknown_1a0[0x20];
    FRotationConversionCache RotationCache;                     // 0x1c0
};

static_assert(offsetof(USceneComponent, Translation) == 0x190);
static_assert(offsetof(USceneComponent, RotationCache) == 0x1c0);
static_assert(offsetof(FRotationConversionCache, CachedRotator) == 0x10);

FRotatorValue* QuatRotator(const FQuat* quat, FRotatorValue* result);
FUObjectBase* SpawnActor(void* world, UClass* type, const FVector* location, const FRotator* rotation,
                         const FActorSpawnParameters& params);

template<class T>
static inline T* CastObject(FUObjectBase* object, UClass* (*type)())
{
    return object && IsA(object, type()) ? (T*)object : nullptr;
}

static __forceinline FVectorValue GetComponentLocation(const USceneComponent* root)
{
    __m128 v = _mm_loadu_ps(root->Translation);
    FVectorValue location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

static __forceinline FRotatorValue QuatToRotator(FRotationConversionCache& cache, FQuat quat)
{
    const __m128 cached = _mm_loadu_ps(&cache.CachedRotation.X);
    if (_mm_movemask_ps(_mm_cmpneq_ps(cached, _mm_loadu_ps(&quat.X))))
    {
        cache.CachedRotation = quat;
        FRotatorValue result;
        cache.CachedRotator = *QuatRotator(&quat, &result);
    }
    return cache.CachedRotator;
}

static __forceinline FVectorValue GetActorLocation(const AWorldTimeAndConditions* actor)
{
    return actor->RootComponent ? GetComponentLocation(actor->RootComponent)
                                : reinterpret_cast<const FVectorValue&>(ZeroVector);
}

static __forceinline FRotatorValue GetActorRotation(const AWorldTimeAndConditions* actor)
{
    auto root = actor->RootComponent;
    return root ? QuatToRotator(root->RotationCache, root->Rotation) : ZeroRotator;
}

static __forceinline ASubstancesAndEffects* SpawnEffects(void* world, UClass* type, const FVector& location,
                                                       const FRotatorValue& rotation, const FActorSpawnParameters& params)
{
    auto actor = SpawnActor(world, type, &location, reinterpret_cast<const FRotator*>(&rotation), params);
    if (actor && HasBase(*actor->Class, *sub_1404a5940()))
        return (ASubstancesAndEffects*)actor;
    return nullptr;
}

void UNextSingleton::ResearchWorld()
{
    hasWTAC = false;
    SAEOperational = false;
    TSManager = nullptr;
    if (!loadData_0e0)
    {
        ++debVal;
        return;
    }
    FActorArray wtacActors;
    const int32 wtacCount = CollectActors(static_cast<UWorld*>(loadData_0e0), {sub_1404b0730()}, wtacActors);

    if (wtacCount > 0)
    {
        WTAC = CastObject<AWorldTimeAndConditions>(wtacActors.Data[0], sub_1404b0730);
        hasWTAC = true;
    }

    FActorArray saeActors;
    const int32 saeCount = CollectActors(static_cast<UWorld*>(loadData_0e0), {sub_1404a5940()}, saeActors);

    if (saeCount > 0)
    {
        SAE = CastObject<ASubstancesAndEffects>(saeActors.Data[0], sub_1404a5940);
        SAEOperational = true;
    }
    else if (hasWTAC == true)
    {
        FActorSpawnParameters params;
        params.SpawnCollisionHandlingOverride = 1;
        FVectorValue location = GetActorLocation(WTAC);
        FRotatorValue rotation = GetActorRotation(WTAC);
        SAE = SpawnEffects(loadData_0e0, sub_1404a5940(), location, rotation, params);
        SAEOperational = true;
    }

    if (SAEOperational == true)
        SAE->MergeWithWorld((UWorld*&)loadData_0e0);
}
