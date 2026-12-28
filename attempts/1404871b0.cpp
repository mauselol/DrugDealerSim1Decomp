// address: 0x1404871b0
// name: UNextSingleton::ReassignWorld
// attempt: 306 of 2215 bytes right, 108 of 582 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_14027e480 = 0x14027e480
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: Unknown_14045dd40 = 0x14045dd40
// uses: Unknown_140465a60 = 0x140465a60
// uses: sub_1404a5d80 = 0x1404a5d80
// uses: sub_1404b0730 = 0x1404b0730
// uses: FMemoryFree = 0x1404ec100
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: ActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
// uses: GEngine = 0x142fdd7b0
#include "types/UNextSingleton.h"
#include "types/ANextSingletonWorldHelper.h"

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
struct WorldContext { uint8 unknown[0x290]; UWorld* World; };
struct FEngineBase { uint8 unknown[0xbc8]; TArray<WorldContext*> Contexts; };

extern ObjectItem** ObjectChunks;
extern int32 ObjectCount;
extern FEngineBase* GEngine;
ActorClass* sub_1404b0730();
ActorClass* sub_1404a5d80();
void InitActorState(ActorState*, UWorld*, ActorClass*);
void AdvanceActor(ActorIterator*);
void Unknown_1402ff420(void*, int32);
void TArrayFloatResizeGrow(void*, int32);
void Unknown_14027e480(void*, int32);
void Unknown_14045dd40(TArray<WorldContext*>*, const TArray<WorldContext*>&);
void Unknown_140465a60(void*);
Level* GetActorLevel(Actor*);
bool Unknown_1402396a0(Actor*);
Collection* ActiveCollection(UWorld*);
UWorld* LevelOuter(Level*);
ActorClass* WorldSettingsClass();
void Unknown_141766e40(void*, uint64);
void FMemoryFree(void*);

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
    bool eligible = !group || group->Type == 2;
    return visible && (current || eligible);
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
            int32 index = actor->Index;
            auto item = index < ObjectCount ? &ObjectChunks[index / 65536][index % 65536] : nullptr;
            if ((item->Flags >> 29) & 1) continue;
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
        Unknown_141766e40(it.State.World, it.State.Handle);
        if (it.State.Spawned.Data) FMemoryFree(it.State.Spawned.Data);
        if (it.State.Actors.Data) FMemoryFree(it.State.Actors.Data);
    }
}

static __forceinline void AddActor(TArray<Actor*>& list, Actor* actor)
{
    int32 index = list.Num;
    int32 newNum = index + 1;
    list.Num = newNum;
    if (newNum > list.Max)
        Unknown_1402ff420(&list, index);
    list.Data[index] = actor;
}

static __forceinline void AddInt(TArray<int32>& list, int32 value)
{
    int32 index = list.Num;
    int32 newNum = index + 1;
    list.Num = newNum;
    if (newNum > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

static __forceinline void AddBool(TArray<bool>& list, bool value)
{
    int32 index = list.Num;
    int32 newNum = index + 1;
    list.Num = newNum;
    if (newNum > list.Max)
        Unknown_14027e480(&list, index);
    list.Data[index] = value;
}

template <class T>
static __forceinline void ResetArray(TArray<T>& list)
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

            TArray<Actor*> wtacActors = { nullptr, 0, 0 };
            {
                auto type = sub_1404b0730();
                alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
                auto& it = *(ActorIterator*)storage;
                it.Flags = 0;
                it.Initialized = false;
                InitActorState(&it.State, world, type);
                it.Initialized = true;
                AdvanceActor(&it);
                while (!it.State.End)
                {
                    AddActor(wtacActors, it.State.Current);
                    Next(it);
                }
                Release(it);
            }
            AddInt(WTACCounts, wtacActors.Num);

            TArray<Actor*> helperActors = { nullptr, 0, 0 };
            {
                auto type = sub_1404a5d80();
                alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
                auto& it = *(ActorIterator*)storage;
                it.Flags = 0;
                it.Initialized = false;
                InitActorState(&it.State, world, type);
                it.Initialized = true;
                AdvanceActor(&it);
                while (!it.State.End)
                {
                    AddActor(helperActors, it.State.Current);
                    Next(it);
                }
                Release(it);
            }

            bool hasHelper = false;
            bool hasMaster = false;
            if (helperActors.Num > 0)
            {
                hasHelper = true;
                anyHelper = true;
                for (int32 j = 0; j < helperActors.Num; ++j)
                {
                    Actor* actor = helperActors.Data[j];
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

            if (helperActors.Data) FMemoryFree(helperActors.Data);
            if (wtacActors.Data) FMemoryFree(wtacActors.Data);
        }

        if (anyMaster == true)
        {
            for (int32 i = contexts.Num - 1; i >= 0; --i)
            {
                if (MasterHelpers.Data[i] == true)
                {
                    loadData_0e0 = contexts.Data[i]->World;
                    worldAssigned = true;
                }
            }
        }
        else if (anyHelper == true)
        {
            for (int32 i = contexts.Num - 1; i >= 0; --i)
            {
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
