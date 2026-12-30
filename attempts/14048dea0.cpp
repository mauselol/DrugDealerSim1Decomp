// address: 0x14048dea0
// name: ANextSingletonWorldHelper::SetMasterState
// attempt: 442 of 978 bytes right, 189 of 250 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: Unknown_14045dd40 = 0x14045dd40
// uses: Unknown_140465a60 = 0x140465a60
// uses: GetNextSingletonData = 0x140478f10
// uses: sub_1404a5d80 = 0x1404a5d80
// uses: FMemoryFree = 0x1404ec100
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: ActiveCollection = 0x14175d1a0
// uses: RemoveSpawnHandler = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: GEngine = 0x142fdd7b0
#include "types/ANextSingletonWorldHelper.h"
#include "types/UNextSingleton.h"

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
extern ObjectItem** ObjectChunks;
extern int32 ObjectCount;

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
enum EActorIteratorFlags : int32
{
    AllActors = 0,
    SkipPendingKill = 1,
    OnlySelectedActors = 2,
    OnlyActiveLevels = 4,
};
struct ActorIterator { EActorIteratorFlags Flags; ActorState State; bool Initialized; };
static inline bool HasFlag(EActorIteratorFlags flags, EActorIteratorFlags wanted)
{
    return (flags & wanted) != 0;
}
void InitActorState(ActorState*, UWorld*, ActorClass*);
void AdvanceActor(ActorIterator*);
Level* GetActorLevel(Actor*);
bool Unknown_1402396a0(Actor*);
Collection* ActiveCollection(UWorld*);
UWorld* LevelOuter(Level*);
ActorClass* WorldSettingsClass();
void RemoveSpawnHandler(UWorld*, uint64);
void FMemoryFree(void*);

static inline UWorld* ActorWorld(void* actor)
{
    using GetWorld = UWorld* (*)(void*);
    return (*(GetWorld**)actor)[0x140 / sizeof(void*)](actor);
}

static inline bool IsA(Actor* actor, ActorClass* type)
{
    auto& chain = actor->Class->Chain;
    auto& target = type->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target;
}

static inline ObjectItem* FindObjectEntry(int32 index)
{
    const int32 entriesPerChunk = 65536;
    if (index < ObjectCount)
    {
        int32 chunk = index / entriesPerChunk;
        int32 offset = index - chunk * entriesPerChunk;
        ObjectItem* entries = ObjectChunks[chunk];
        return entries + offset;
    }
    return nullptr;
}

static inline bool IsMarked(Actor* actor)
{
    return (FindObjectEntry(actor->Index)->Flags & (1 << 29)) != 0;
}

static inline bool LevelPasses(EActorIteratorFlags flags, Level* level)
{
    if (HasFlag(flags, OnlyActiveLevels))
    {
        const bool visible = (level->Visible & 16) || (level->Associating & 16);
        Collection* group = level->Group;
        Collection* active = level->Owner ? ActiveCollection(level->Owner) : nullptr;
        const bool current = !active || group == active;
        const bool shared = !group || group->Type == 2;
        const bool eligible = current || shared;
        return visible && eligible;
    }
    return true;
}

static __forceinline void Next(ActorIterator& it)
{
    auto& state = it.State;
    UWorld* world = state.World;
    for (int32 i = state.Index + 1; i < state.Actors.Num + state.Spawned.Num; ++i)
    {
        Actor* actor = i < state.Actors.Num ? state.Actors.Data[i] : state.Spawned.Data[i - state.Actors.Num];
        ++state.Considered;
        if (!actor) continue;
        auto level = GetActorLevel(actor);
        if (!level) continue;
        if (HasFlag(it.Flags, SkipPendingKill) && IsMarked(actor)) continue;
        if (HasFlag(it.Flags, OnlySelectedActors) && !Unknown_1402396a0(actor)) continue;
        if (!LevelPasses(it.Flags, level)) continue;
        if (LevelOuter(level) != world) continue;
        if (GetActorLevel(actor) != ((WorldView*)world)->PersistentLevel && IsA(actor, WorldSettingsClass())) continue;
        state.Current = actor;
        state.Index = i;
        return;
    }
    state.Current = nullptr;
    state.End = true;
}

static inline void Release(ActorIterator& it)
{
    if (it.Initialized)
    {
        it.Initialized = false;
        RemoveSpawnHandler(it.State.World, it.State.Handle);
        if (it.State.Spawned.Data) FMemoryFree(it.State.Spawned.Data);
        if (it.State.Actors.Data) FMemoryFree(it.State.Actors.Data);
    }
}

ActorClass* sub_1404a5d80();
struct WorldContext { uint8 unknown[0x290]; UWorld* World; };
struct FEngineBase { uint8 unknown[0xbc8]; TArray<WorldContext*> Contexts; };
extern FEngineBase* GEngine;
UNextSingleton* GetNextSingletonData(bool&);
void Unknown_14045dd40(TArray<WorldContext*>*, const TArray<WorldContext*>&);
void Unknown_140465a60(void*);

static __forceinline void ClearMasterWorld(UWorld* world)
{
    auto type = sub_1404a5d80();
    // Unreal stores the optional iterator state in aligned inline storage.
    alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
    auto& it = *(ActorIterator*)storage;
    it.Flags = AllActors;
    it.Initialized = false;
    InitActorState(&it.State, world, type);
    it.Initialized = true;
    AdvanceActor(&it);
    while (!it.State.End)
    {
        auto actor = it.State.Current;
        auto helper = actor && IsA(actor, sub_1404a5d80()) ? (ANextSingletonWorldHelper*)actor : nullptr;
        // NOTE: the game assumes every actor returned by the iterator is a helper.
        helper->MasterWorld = false;
        Next(it);
    }
    Release(it);
}

void ANextSingletonWorldHelper::SetMasterState(bool master)
{
    MasterWorld = master;
    validSingleton = false;
    auto singleton = GetNextSingletonData(validSingleton);
    tempWorld = ActorWorld(this);
    if (validSingleton == true)
    {
        if (master == true)
        {
            TArray<WorldContext*> contexts;
            Unknown_14045dd40(&contexts, GEngine->Contexts);
            uint32 count = contexts.Num;
            if ((int32)count > 0)
            {
                auto data = contexts.Data;
                for (int32 i = 0; i < (int32)count; ++i)
                    ClearMasterWorld(data[i]->World);
                MasterWorld = true;
            }
            singleton->loadData_0e0 = tempWorld;
            Unknown_140465a60(&contexts);
        }
        else if (!singleton->loadData_0e0) singleton->loadData_0e0 = tempWorld;
    }
    else ++debVal;
}
