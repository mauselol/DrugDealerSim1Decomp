// address: 0x1404807f0
// name: ASubstancesAndEffects::MergeWithWorld
// attempt: 1313 of 8024 bytes right, 827 of 2063 instructions match
// uses: ??0FActorSpawnParameters@@QEAA@XZ = 0x141752890
// uses: Unknown_1405533d0 = 0x1405533d0
// uses: ZeroVector = 0x142ddaac0
// uses: ZeroRotator = 0x142ddaad0
// uses: HumanoidActorStaticClass = 0x1404a26f0
// uses: AS_THCStaticClass = 0x14049a7f0
// uses: AS_THCSativaStaticClass = 0x14049a8b0
// uses: AS_AmfetaminaStaticClass = 0x140499dd0
// uses: AS_MetaamfetaminaStaticClass = 0x14049a0d0
// uses: AS_MDMAStaticClass = 0x14049a010
// uses: AS_ErgolinaStaticClass = 0x140499f50
// uses: AS_TryptaminaStaticClass = 0x14049a970
// uses: AS_PsylocybinaStaticClass = 0x14049a2f0
// uses: AS_AlkaloidStaticClass = 0x140499d10
// uses: AS_DiamorfinaStaticClass = 0x140499e90
// uses: AS_PiperydynaStaticClass = 0x14049a190
// uses: TriggeredDrugEffectStaticClass = 0x1404acb20
// uses: ActiveSubstanceStaticClass = 0x14049b2f0
// uses: Unknown_14045d300 = 0x14045d300
// uses: Unknown_14045d1c0 = 0x14045d1c0
// uses: Unknown_14045d210 = 0x14045d210
// uses: Unknown_14045d030 = 0x14045d030
// uses: Unknown_14045d120 = 0x14045d120
// uses: Unknown_14045d0d0 = 0x14045d0d0
// uses: Unknown_14045d080 = 0x14045d080
// uses: Unknown_14045d260 = 0x14045d260
// uses: Unknown_14045d170 = 0x14045d170
// uses: Unknown_14045cfe0 = 0x14045cfe0
// uses: Unknown_14045dc10 = 0x14045dc10
// uses: Unknown_140465bc0 = 0x140465bc0
// uses: StepToNextActor = 0x1402e14f0
// uses: ??0FSearchState@@QEAA@PEAVUWorld@@U?$TSubclassOf@UAActor@@@@@Z = 0x1402e0ad0
// uses: SpawnActor = 0x141444250
// uses: Unknown_141766e40 = 0x141766e40
// uses: FMemoryFree = 0x1404ec100
// uses: GetActorLevel = 0x141187090
// uses: GetLevelWorld = 0x1405b20f0
// uses: GetActiveCollection = 0x14175d1a0
// uses: GetWorldSettingsClass = 0x1418aeb10
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: Unknown_140475070 = 0x140475070
// uses: Unknown_140469300 = 0x140469300
// uses: Unknown_14048a0a0 = 0x14048a0a0
// uses: Unknown_140488e30 = 0x140488e30
// uses: Unknown_14045a650 = 0x14045a650
#include "types/ASubstancesAndEffects.h"
#include "types/FTriggeredEffectSet.h"
#include <intrin.h>

struct FClassBaseChain
{
    FClassBaseChain** Bases;
    int32 Depth;
};

struct FClassFields
{
    uint8 unknown_000[0x30];
    UClass* SuperStruct;                                        // 0x030
    uint8 unknown_038[0x50];
};

class UClass : public FClassFields, public FClassBaseChain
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
extern FVector ZeroVector;
extern FRotator ZeroRotator;

void StepToNextActor(FActorSearch* search);
bool Unknown_1402396a0(const AActor* actor);
ULevel* GetActorLevel(const AActor* actor);
UWorld* GetLevelWorld(const ULevel* level);
FLevelCollection* GetActiveCollection(const UWorld* world);
void Unknown_141766e40(void* object, FDelegateHandle value);
void FMemoryFree(void* memory);
ULevel* GetActorLevel(const AActor* actor);
UClass* GetWorldSettingsClass();
void* Unknown_1405533d0(void* a, const FVector* b);
void* SpawnActor(void* world, UClass* type, const FVector* location, const FRotator* rotation,
                 const struct FActorSpawnParameters& params);
UClass* ActiveSubstanceStaticClass();
UClass* HumanoidActorStaticClass();
UClass* AS_THCStaticClass();
UClass* AS_THCSativaStaticClass();
UClass* AS_AmfetaminaStaticClass();
UClass* AS_MetaamfetaminaStaticClass();
UClass* AS_MDMAStaticClass();
UClass* AS_ErgolinaStaticClass();
UClass* AS_TryptaminaStaticClass();
UClass* AS_PsylocybinaStaticClass();
UClass* AS_AlkaloidStaticClass();
UClass* AS_DiamorfinaStaticClass();
UClass* AS_PiperydynaStaticClass();
UClass* TriggeredDrugEffectStaticClass();
bool Unknown_14045d300(const AActor* actor);
bool Unknown_14045d1c0(const AActor* actor);
bool Unknown_14045d210(const AActor* actor);
bool Unknown_14045d030(const AActor* actor);
bool Unknown_14045d120(const AActor* actor);
bool Unknown_14045d0d0(const AActor* actor);
bool Unknown_14045d080(const AActor* actor);
bool Unknown_14045d260(const AActor* actor);
bool Unknown_14045d170(const AActor* actor);
bool Unknown_14045cfe0(const AActor* actor);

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
    alignas(FSearchState) uint8 Storage[sizeof(FSearchState)];
    bool IsSet;

    __forceinline FOptionalState() : IsSet(false) {}
    __forceinline ~FOptionalState() { Reset(); }

    __forceinline FSearchState* operator->() { return (FSearchState*)Storage; }

    __forceinline void Fill(UWorld* world, TSubclassOf<AActor> type)
    {
        Reset();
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

void Unknown_14045dc10(void* search, UWorld* world, TSubclassOf<AActor> type, EActorSearchFlags flags);
void Unknown_140465bc0(void* search);
int32* Unknown_140475070(void* map, int32* outId, const void* value);
struct FAllocatedEntry { int32 Id; int32 Pad; void* Entry; };
void Unknown_140469300(void* map, FAllocatedEntry* out);
void Unknown_14048a0a0(void* map, int32 id, int32 flag);
void Unknown_140488e30(void* map);
void Unknown_14045a650(void* map, int32* outId, UWorld** worldPtr, int32 flags);

namespace {
struct FReusableSearch
{
    EActorSearchFlags Flags;
    alignas(FSearchState) uint8 Storage[sizeof(FSearchState)]; // 0x08

    __forceinline FSearchState* operator->() { return (FSearchState*)Storage; }
    __forceinline void Init(UWorld* world, TSubclassOf<AActor> type, EActorSearchFlags flags)
    {
        Unknown_14045dc10(this, world, type, flags);
    }
    __forceinline void Release() { Unknown_140465bc0(Storage); }
    __forceinline explicit operator bool() { return !(*this)->AtEnd; }
    __forceinline AActor* operator*() { return (*this)->Current; }
    __forceinline void Advance() { StepToNextActor((FActorSearch*)this); }
};
}

static inline UClass* CheckSavedBlueprint(UClass* savedBlueprint, UClass* baseClass)
{
    for (UClass* cls = savedBlueprint; cls != nullptr; cls = cls->SuperStruct)
    {
        if (cls == baseClass)
            return savedBlueprint;
    }
    return nullptr;
}

static inline AActor* SpawnFallback(UClass*& savedBlueprint, UClass* (*baseClass)(), UClass* (*defaultClass)(),
                                    bool (*validator)(const AActor*), UWorld*& world,
                                    const FVector& location, const FRotator& rotation,
                                    const FActorSpawnParameters& params)
{
    UClass* spawnClass = nullptr;
    if (savedBlueprint != nullptr)
    {
        UClass* base = baseClass();
        if (CheckSavedBlueprint(savedBlueprint, base) != nullptr)
            spawnClass = savedBlueprint;
    }
    if (spawnClass == nullptr)
        spawnClass = defaultClass();
    AActor* actor = (AActor*)SpawnActor(world, spawnClass, &location, &rotation, params);
    return actor && validator(actor) ? actor : nullptr;
}

// The nine simple ensure-blocks share one template: find a live actor of the class,
// or spawn one with the saved Blueprint class when that class derives from the base.
static inline AActor* FindOrSpawn(AActor*& saved, UClass* (*wantedClass)(), bool (*validator)(const AActor*),
                                  UClass*& savedBlueprint, UClass* (*baseClass)(), UWorld*& world,
                                  const FVector& location, const FRotator& rotation,
                                  const FActorSpawnParameters& params)
{
    if (saved == nullptr)
    {
        FReusableSearch search;
        search.Init(world, { wantedClass() }, NoSearchFlags);
        for (; search; search.Advance())
        {
            AActor* actor = *search;
            saved = actor && validator(actor) ? actor : nullptr;
        }
        search.Release();
    }
    if (saved == nullptr)
        saved = SpawnFallback(savedBlueprint, baseClass, wantedClass, validator,
                              world, location, rotation, params);
    return saved;
}

// The last three ensure-blocks inline the actor-search filter instead of calling a validator helper.
static __forceinline AActor* FindOrSpawnInlined(AActor*& saved, UClass* (*wantedClass)(),
                                         bool (*validator)(const AActor*),
                                         UClass*& savedBlueprint, UClass* (*baseClass)(), UWorld*& world,
                                         const FVector& location, const FRotator& rotation,
                                         const FActorSpawnParameters& params)
{
    if (saved == nullptr)
    {
        FActorSearchBase search(NoSearchFlags, world, { wantedClass() });
        StepToNextActor((FActorSearch*)&search);
        for (; search; search.Advance())
        {
            AActor* actor = *search;
            saved = actor && IsA(actor, wantedClass()) ? actor : nullptr;
        }
    }
    if (saved == nullptr)
        saved = SpawnFallback(savedBlueprint, baseClass, wantedClass, validator,
                              world, location, rotation, params);
    return saved;
}

static inline bool IsDiamorfina(const AActor* actor)
{
    return IsA(actor, AS_DiamorfinaStaticClass());
}

static inline bool IsPiperydyna(const AActor* actor)
{
    return IsA(actor, AS_PiperydynaStaticClass());
}

struct FEffectEntry
{
    void* Value;
    int32 NextFreeId;
    int32 HashNextId;
};

// Unreal's inlined pointer hash used by the sparse set.
static inline uint32 HashEffectPointer(const void* ptr)
{
    uint32 k = (uint32)((uint64)ptr >> 4);
    uint32 h = 0x9e3779b9u - k;
    uint32 x = k << 8;
    h ^= x;
    uint32 y = h >> 13;
    uint32 z = -(k + h);
    k -= h;
    z ^= y;
    k -= z;
    y = z >> 12;
    k ^= y;
    h -= k;
    y = k;
    h -= z;
    y <<= 16;
    h ^= y;
    z -= h;
    y = h;
    z -= k;
    y >>= 5;
    z ^= y;
    k -= h;
    k -= z;
    y = z;
    z -= k;
    y >>= 3;
    k ^= y;
    h -= k;
    y = k;
    h -= z;
    y <<= 10;
    h ^= y;
    z -= h;
    h >>= 15;
    z -= k;
    z ^= h;
    return z;
}

static inline int32 NextBucketCount(int32 count)
{
    if (count < 4)
        return 1;
    unsigned long high, low;
    _BitScanReverse(&high, (unsigned long)((count >> 1) + 8));
    _BitScanReverse(&low, (unsigned long)((count >> 1) + 7));
    int32 bits = 32 - (int32)low;
    int32 sign = ((31 - (int32)high) << 26) >> 31;
    return 1 << (bits & ~sign);
}

// Inserts an already allocated entry into a TSet-like sparse storage: link into the
// sparse array if already present, otherwise grow the hash or insert into a bucket.
static __forceinline void InsertEffect(FTriggeredEffectSet* set, void* value, int32 id, int32 count)
{
    if (count != 1)
    {
        int32 existing;
        int32* found = Unknown_140475070(set, &existing, value);
        if (*found != -1)
        {
            ((void**)set->Sparse.Elements.Data)[*found] = value;
            Unknown_14048a0a0(set, *found, 1);
            return;
        }
    }
    int32 growth = NextBucketCount(count);
    if (count > 0 && (set->HashSize == 0 || set->HashSize < growth))
    {
        set->HashSize = growth;
        Unknown_140488e30(set);
        return;
    }
    int32* hash = set->Hash.Secondary ? set->Hash.Secondary : &set->Hash.Inline;
    uint32 slot = HashEffectPointer(*(void**)value) & ((uint32)set->HashSize - 1);
    ((FEffectEntry*)value)->HashNextId = hash[slot];
    hash[slot] = id;
}

void ASubstancesAndEffects::MergeWithWorld(UWorld*& world)
{
    FActorSpawnParameters params;

    // +0x044..+0x138: pick the spawn location/rotation from the transform holder, or defaults.
    struct FSpawnHolder
    {
        uint8 unknown_000[0x180];
        FRotator Rotation180;                                   // 0x180
        float RotationPad;
        FVector Location;                                       // 0x190
        uint8 unknown_19c[0x24];
        FRotator OtherRotation1c0;                              // 0x1c0
        float OtherRotationPad;
        FVector Bounds;                                         // 0x1d0
    };
    FSpawnHolder* holder = (FSpawnHolder*)*(uint8**)((uint8*)this + 0x158);
    FVector location;
    FRotator rotation;
    if (holder)
    {
        location = holder->Location;
        if (holder->Rotation180.Pitch != holder->OtherRotation1c0.Pitch ||
            holder->Rotation180.Yaw != holder->OtherRotation1c0.Yaw ||
            holder->Rotation180.Roll != holder->OtherRotation1c0.Roll ||
            holder->RotationPad != holder->OtherRotationPad)
        {
            holder->OtherRotation1c0 = holder->Rotation180;
            holder->OtherRotationPad = holder->RotationPad;
            FVector* adjusted = (FVector*)Unknown_1405533d0(&holder->OtherRotation1c0, &location);
            holder->Bounds = *adjusted;
        }
        rotation = *(FRotator*)&holder->Bounds;
    }
    else
    {
        location = ZeroVector;
        rotation = ZeroRotator;
    }

    // +0x13d..+0x21c: health is kept in sync with the owning substances actor.
    if (HealthObject == nullptr)
    {
        FReusableSearch search;
        search.Init(world, { HumanoidActorStaticClass() }, NoSearchFlags);
        for (; search; search.Advance())
        {
            AActor* actor = *search;
            if (actor && Unknown_14045d300(actor) && HealthObject != (AHumanoidActor*)actor)
                HealthObject = (AHumanoidActor*)actor;
        }
        search.Release();
    }
    if (HealthObject == nullptr)
        HealthObject = (AHumanoidActor*)SpawnFallback((UClass*&)BPT_HealthObject.Class,
            HumanoidActorStaticClass, HumanoidActorStaticClass, Unknown_14045d300,
            world, location, rotation, params);
    if (*(void**)((uint8*)HealthObject + 0x470) != this)
        *(void**)((uint8*)HealthObject + 0x470) = this;

    // +0x223..+0x923: nine system actors, each found in the world or spawned.
    FindOrSpawn((AActor*&)BD_THC, AS_THCStaticClass, Unknown_14045d1c0,
                (UClass*&)BPT_THC.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_THCSativa, AS_THCSativaStaticClass, Unknown_14045d210,
                (UClass*&)BPT_THCSativa.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_Amfetamina, AS_AmfetaminaStaticClass, Unknown_14045d030,
                (UClass*&)BPT_Amfetamina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_Metaamfetamina, AS_MetaamfetaminaStaticClass, Unknown_14045d120,
                (UClass*&)BPT_Metaamfetamina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_MDMA, AS_MDMAStaticClass, Unknown_14045d0d0,
                (UClass*&)BPT_MDMA.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_Ergolina, AS_ErgolinaStaticClass, Unknown_14045d080,
                (UClass*&)BPT_Ergolina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_Tryptamina, AS_TryptaminaStaticClass, Unknown_14045d260,
                (UClass*&)BPT_Tryptamina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawn((AActor*&)BD_Psylocybina, AS_PsylocybinaStaticClass, Unknown_14045d170,
                (UClass*&)BPT_Psylocybina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);

    // +0x923..+0x15cf: three more substances whose search filter is inlined.
    FindOrSpawnInlined((AActor*&)BD_Alkaloid, AS_AlkaloidStaticClass, Unknown_14045cfe0,
                       (UClass*&)BPT_Alkaloid.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawnInlined((AActor*&)BD_Diamorfina, AS_DiamorfinaStaticClass, IsDiamorfina,
                       (UClass*&)BPT_Diamorfina.Class, ActiveSubstanceStaticClass, world, location, rotation, params);
    FindOrSpawnInlined((AActor*&)BD_Piperydyna, AS_PiperydynaStaticClass, IsPiperydyna,
                       (UClass*&)BPT_Piperydyna.Class, ActiveSubstanceStaticClass, world, location, rotation, params);

    // +0x15cf..+0x1f13: final pass over triggered drug effects, wiring them into the substance sets.
    FActorSearch search(world, { TriggeredDrugEffectStaticClass() });
    for (; search; search.Advance())
    {
        AActor* actor = *search;
        if (!actor || !IsA(actor, TriggeredDrugEffectStaticClass()))
            continue;

        *(void**)((uint8*)actor + 0x4a8) = HealthObject;
        int32 ids[11];
        int32* found = Unknown_140475070(&TDES_THC_raw, &ids[0], actor);
        bool anyFound = *found != -1;
        found = Unknown_140475070(&TDES_THCSativa_raw, &ids[1], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Amfetamina_raw, &ids[2], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Metaamfetamina_raw, &ids[3], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_MDMA_raw, &ids[4], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Ergolina_raw, &ids[5], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Tryptamina_raw, &ids[6], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Psylocybina_raw, &ids[7], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Alkaloid_raw, &ids[8], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Diamorfina_raw, &ids[9], actor);
        if (*found != -1) anyFound = true;
        found = Unknown_140475070(&TDES_Piperydyna_raw, &ids[10], actor);
        bool lastFound = *found != -1;

        if (!lastFound && !anyFound)
        {
            const int32 selector = *(int32*)((uint8*)actor + 0x32c);
            int32 outId;
            bool defaultCase = false;
            switch (selector)
            {
            case 1:
                Unknown_14045a650(&TDES_THC_raw, &outId, &world, 0);
                break;
            case 2:
                Unknown_14045a650(&TDES_THCSativa_raw, &outId, &world, 0);
                break;
            case 3:
                Unknown_14045a650(&TDES_Amfetamina_raw, &outId, &world, 0);
                break;
            case 4:
                Unknown_14045a650(&TDES_Metaamfetamina_raw, &outId, &world, 0);
                break;
            case 5:
                Unknown_14045a650(&TDES_MDMA_raw, &outId, &world, 0);
                break;
            case 6:
            {
                FTriggeredEffectSet* set = (FTriggeredEffectSet*)&TDES_Ergolina_raw;
                FAllocatedEntry alloc;
                Unknown_140469300(set, &alloc);
                FEffectEntry* entry = (FEffectEntry*)alloc.Entry;
                if (entry)
                {
                    entry->Value = actor;
                    entry->HashNextId = -1;
                }
                int32 count = set->Sparse.Elements.Num - set->Sparse.NumFreeIndices;
                InsertEffect(set, entry, alloc.Id, count);
                break;
            }
            case 7:
                Unknown_14045a650(&TDES_Tryptamina_raw, &outId, &world, 0);
                break;
            case 8:
                Unknown_14045a650(&TDES_Psylocybina_raw, &outId, &world, 0);
                break;
            case 9:
                Unknown_14045a650(&TDES_Alkaloid_raw, &outId, &world, 0);
                break;
            case 10:
                Unknown_14045a650(&TDES_Diamorfina_raw, &outId, &world, 0);
                break;
            case 11:
                Unknown_14045a650(&TDES_Piperydyna_raw, &outId, &world, 0);
                break;
            default:
                defaultCase = true;
                break;
            }

            if (selector == 0 || (selector > 0 && defaultCase))
            {
                FTriggeredEffectSet* set = (FTriggeredEffectSet*)&StdEffectsList_raw;
                int32 lookup;
                int32* found = Unknown_140475070(set, &lookup, actor);
                if (*found == -1)
                {
                    FAllocatedEntry alloc;
                    Unknown_140469300(set, &alloc);
                    FEffectEntry* entry = (FEffectEntry*)alloc.Entry;
                    if (entry)
                    {
                        entry->Value = actor;
                        entry->HashNextId = -1;
                    }
                    int32 count = set->Sparse.Elements.Num - set->Sparse.NumFreeIndices;
                    InsertEffect(set, entry, alloc.Id, count);
                }
            }
        }
    }
}
