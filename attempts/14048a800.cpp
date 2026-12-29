// address: 0x14048a800
// name: UNextSingleton::ResearchWorld
// attempt: 131 of 2108 bytes right, 204 of 532 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: ASubstancesAndEffects::MergeWithWorld = 0x1404807f0
// uses: sub_1404a5940 = 0x1404a5940
// uses: sub_1404b0730 = 0x1404b0730
// uses: FMemoryFree = 0x1404ec100
// uses: QuatRotator = 0x1405533d0
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: SpawnActor = 0x141444250
// uses: InitSpawnParameters = 0x141752890
// uses: ActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: ZeroVector = 0x142ddaac0
// uses: ZeroRotator = 0x142ddaad0
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
#include "types/UNextSingleton.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AWorldTimeAndConditions.h"
#include <intrin.h>

struct ClassChain
{
    ClassChain** Bases;
    int32 Depth;
};
struct ActorClass { uint8 unknown[0x88]; ClassChain Chain; };
struct Actor { void* VTable; int32 Flags, Index; ActorClass* Class; };
struct Collection { int32 Type; };
struct Level
{
    uint8 unknown[0xc0];
    UWorld* Owner;
    uint8 unknownC8[0x134];
    uint8 Visible, Associating;
    uint8 unknown1FE[0x52];
    Collection* Group;
};
struct WorldView { uint8 unknown[0x30]; Level* PersistentLevel; };
struct ObjectItem { void* Object; uint32 Flags; int32 Cluster, Serial; };
struct ActorState
{
    UWorld* World;
    TArray<Actor*> Actors;
    int32 Index;
    bool End;
    int32 Considered;
    Actor* Current;
    TArray<Actor*> Spawned;
    ActorClass* Class;
    uint64 Handle;
};
struct ActorIterator { uint32 Flags; ActorState State; bool Initialized; };
struct SpawnParameters
{
    FName Name;
    void *Template, *Owner, *Instigator, *OverrideLevel;
    uint8 CollisionHandling;
    uint16 Flags;
    uint32 ObjectFlags;
};
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline operator FVector() const { return FVector{X, Y, Z}; }
};
struct FRotatorValue
{
    float Pitch, Yaw, Roll;
    __forceinline FRotatorValue() {}
    __forceinline operator FRotator() const { return FRotator{Pitch, Yaw, Roll}; }
};
struct SceneComponent
{
    uint8 unknown_000[0x180];
    float Rotation[4], Translation[4];
    uint8 unknown_1a0[0x20];
    float CachedRotation[4];
    FRotatorValue CachedRotator;
};
}

extern ObjectItem** ObjectChunks;
extern int32 ObjectCount;
extern FVector ZeroVector;
extern FRotator ZeroRotator;
ActorClass* sub_1404b0730();
ActorClass* sub_1404a5940();
void InitActorState(ActorState*, UWorld*, ActorClass*);
void AdvanceActor(ActorIterator*);
void Unknown_1402ff420(void*, int32);
Level* GetActorLevel(Actor*);
bool Unknown_1402396a0(Actor*);
Collection* ActiveCollection(UWorld*);
UWorld* LevelOuter(Level*);
ActorClass* WorldSettingsClass();
void Unknown_141766e40(void*, uint64);
void FMemoryFree(void*);
void InitSpawnParameters(SpawnParameters*);
FRotatorValue* QuatRotator(const __m128*, FRotatorValue*);
Actor* SpawnActor(void*, ActorClass*, const FVector&, const FRotator&, const SpawnParameters&);

static inline bool IsA(Actor* actor, ActorClass* type)
{
    auto& chain = actor->Class->Chain;
    auto& target = type->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target;
}

static __forceinline bool ActiveLevel(Level* level)
{
    auto group = level->Group;
    bool visible = (level->Visible & 16) || (level->Associating & 16);
    auto active = level->Owner ? ActiveCollection(level->Owner) : nullptr;
    bool current = !active || group == active;
    bool eligible = !group || group->Type == 2;
    return visible && (current || eligible);
}

static __forceinline void Next(ActorIterator& it)
{
    auto& state = it.State;
    UWorld* world = state.World;
    uint32 i = state.Index + 1;
    if (i >= state.Actors.Num + state.Spawned.Num)
    {
        state.Current = nullptr;
        state.End = true;
        return;
    }
    for (;;)
    {
        Actor* actor = i < state.Actors.Num ? state.Actors.Data[i] : state.Spawned.Data[i - state.Actors.Num];
        ++state.Considered;
        if (actor)
        {
            auto level = GetActorLevel(actor);
            if (level)
            {
                bool eligible = true;
                if (it.Flags & 1)
                {
                    uint64 index = actor->Index;
                    auto item = index < ObjectCount ? &ObjectChunks[index / 65536][index % 65536] : nullptr;
                    uint32 flags = item->Flags;
                    if ((flags >> 29) & 1) eligible = false;
                }
                if (eligible)
                {
                    if (((it.Flags >> 1) & 1) && !Unknown_1402396a0(actor))
                        eligible = false;
                }
                if (eligible && ((it.Flags >> 2) & 1) && !ActiveLevel(level)) eligible = false;
                if (eligible && LevelOuter(level) == world)
                {
                    if (GetActorLevel(actor) == ((WorldView*)world)->PersistentLevel || !IsA(actor, WorldSettingsClass()))
                    {
                        state.Index = i;
                        state.Current = actor;
                        return;
                    }
                }
            }
        }
        ++i;
        if (i >= state.Actors.Num + state.Spawned.Num) break;
    }
    state.Current = nullptr;
    state.End = true;
}

static inline void Release(ActorIterator& it)
{
    if (it.Initialized)
    {
        it.Initialized = false;
        Unknown_141766e40(it.State.World, it.State.Handle);
        if (it.State.Spawned.Data) FMemoryFree(it.State.Spawned.Data);
        if (it.State.Actors.Data) FMemoryFree(it.State.Actors.Data);
    }
}

static __forceinline void AddActor(TArray<Actor*>& list, Actor* actor)
{
    uint32 index = list.Num;
    int64 newNum = index + 1;
    list.Num = newNum;
    if (newNum > list.Max)
        Unknown_1402ff420(&list, index);
    list.Data[index] = actor;
}

static inline FVectorValue Location(SceneComponent* root)
{
    if (!root) return reinterpret_cast<const FVectorValue&>(ZeroVector);
    auto v = _mm_loadu_ps(root->Translation);
    FVectorValue result;
    _mm_store_ss(&result.X, v);
    _mm_store_ss(&result.Z, _mm_shuffle_ps(v, v, 0xaa));
    _mm_store_ss(&result.Y, _mm_shuffle_ps(v, v, 0x55));
    return result;
}

static inline void Rotation(SceneComponent* root, FRotatorValue& rot)
{
    if (!root)
    {
        rot = reinterpret_cast<const FRotatorValue&>(ZeroRotator);
        return;
    }
    auto q = _mm_loadu_ps(root->Rotation);
    auto cached = _mm_loadu_ps(root->CachedRotation);
    if (_mm_movemask_ps(_mm_cmpneq_ps(cached, q)))
    {
        _mm_storeu_ps(root->CachedRotation, q);
        root->CachedRotator = *QuatRotator(&q, &rot);
    }
    rot = root->CachedRotator;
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

    TArray<Actor*> wtacActors = { nullptr, 0, 0 };
    {
        auto type = sub_1404b0730();
        alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
        auto& it = *(ActorIterator*)storage;
        it.Flags = 0;
        it.Initialized = false;
        InitActorState(&it.State, (UWorld*)loadData_0e0, type);
        it.Initialized = true;
        AdvanceActor(&it);
        while (!it.State.End)
        {
            AddActor(wtacActors, it.State.Current);
            Next(it);
        }
        Release(it);
    }

    if (wtacActors.Num > 0)
    {
        Actor* actor = wtacActors.Data[0];
        WTAC = actor && IsA(actor, sub_1404b0730()) ? (AWorldTimeAndConditions*)actor : nullptr;
        hasWTAC = true;
    }

    TArray<Actor*> saeActors = { nullptr, 0, 0 };
    {
        auto type = sub_1404a5940();
        alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
        auto& it = *(ActorIterator*)storage;
        it.Flags = 0;
        it.Initialized = false;
        InitActorState(&it.State, (UWorld*)loadData_0e0, type);
        it.Initialized = true;
        AdvanceActor(&it);
        while (!it.State.End)
        {
            AddActor(saeActors, it.State.Current);
            Next(it);
        }
        Release(it);
    }

    if (0 < saeActors.Num)
    {
        Actor* actor = saeActors.Data[0];
        SAE = actor && IsA(actor, sub_1404a5940()) ? (ASubstancesAndEffects*)actor : nullptr;
        SAEOperational = true;
    }
    else if (hasWTAC == true)
    {
        SpawnParameters params;
        InitSpawnParameters(&params);
        params.CollisionHandling = 1;
        SceneComponent* root = *(SceneComponent**)((uint8*)WTAC + 0x158);
        FVectorValue loc = Location(root);
        FVector location = loc;
        SAEOperational = true;
        FRotatorValue rot;
        Rotation(root, rot);
        FRotator rotation = rot;
        Actor* actor = SpawnActor(loadData_0e0, sub_1404a5940(), location, rotation, params);
        SAE = actor && IsA(actor, sub_1404a5940()) ? (ASubstancesAndEffects*)actor : nullptr;
    }

    if (SAEOperational == true)
        SAE->MergeWithWorld((UWorld*&)loadData_0e0);

    if (saeActors.Data) FMemoryFree(saeActors.Data);
    if (wtacActors.Data) FMemoryFree(wtacActors.Data);
}
