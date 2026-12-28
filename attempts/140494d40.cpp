// address: 0x140494d40
// name: ATriggeredDrugEffect::ValidatePTRS
// attempt: 336 of 838 bytes right, 143 of 210 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: sub_1404a5940 = 0x1404a5940
// uses: FMemoryFree = 0x1404ec100
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: ActiveCollection = 0x14175d1a0
// uses: RemoveSpawnHandler = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
#include "types/ATriggeredDrugEffect.h"
class UWorld;

struct ClassChain
{
    ClassChain** Bases;
    int32 Depth;
};
struct ActorClass { uint8 unknown[0x88]; ClassChain Chain; };
struct Actor { void* VTable; int32 Flags, Index; ActorClass* Class; };
struct Collection { uint32 Type; };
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
struct ActorIterator { uint32 Flags; ActorState State; bool Initialized; };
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

static __forceinline bool ActiveLevel(Level* level)
{
    bool visible = (level->Visible & 16) || (level->Associating & 16);
    auto group = level->Group;
    auto active = level->Owner ? ActiveCollection(level->Owner) : nullptr;
    bool current = !active || group == active;
    bool shared = !group || group->Type == 2;
    bool eligible = current || shared;
    return visible && eligible;
}

static inline ObjectItem* ObjectAt(int32 index)
{
    if (index < ObjectCount)
    {
        int32 chunk = index / 65536;
        int32 offset = index - chunk * 65536;
        return &ObjectChunks[chunk][offset];
    }
    return nullptr;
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
        if (it.Flags & 1)
        {
            bool pendingKill = (ObjectAt(actor->Index)->Flags >> 29) & 1;
            if (pendingKill) continue;
        }
        if (((it.Flags >> 1) & 1) && !Unknown_1402396a0(actor)) continue;
        if (((it.Flags >> 2) & 1) && !ActiveLevel(level)) continue;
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

ActorClass* sub_1404a5940();

void ATriggeredDrugEffect::ValidatePTRS()
{
    auto type = sub_1404a5940();
    auto world = ActorWorld(this);
    // Unreal stores the optional iterator state in aligned inline storage.
    alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
    auto& it = *(ActorIterator*)storage;
    it.Flags = 0;
    it.Initialized = false;
    InitActorState(&it.State, world, type);
    it.Initialized = true;
    AdvanceActor(&it);
    while (!it.State.End)
    {
        auto actor = it.State.Current;
        rootHandler = actor && IsA(actor, sub_1404a5940()) ? (ASubstancesAndEffects*)actor : nullptr;
        if (rootHandler) break;
        Next(it);
    }
    Release(it);
}
