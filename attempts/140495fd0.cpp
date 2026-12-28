// address: 0x140495fd0
// name: ACepWeatherProfile::init
// attempt: 463 of 3821 bytes right, 418 of 895 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: ASeasonProfile::Unknown_140495860 = 0x140495860
// uses: Unknown_1404991c0 = 0x1404991c0
// uses: sub_1404a7070 = 0x1404a7070
// uses: FMemoryFree = 0x1404ec100
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: ActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
#include "types/ACepWeatherProfile.h"
#include "types/ASeasonProfile.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UAirComponent.h"
#include "types/USeasonAstralComponent.h"

struct UWorld;
struct FDelegateHandle { uint64 ID; };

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
    FDelegateHandle Handle;
};
struct ActorIterator { uint32 Flags; ActorState State; bool Initialized; };

void InitActorState(ActorState*, UWorld*, ActorClass*);
void AdvanceActor(ActorIterator*);
Level* GetActorLevel(Actor*);
bool Unknown_1402396a0(Actor*);
Collection* ActiveCollection(UWorld*);
UWorld* LevelOuter(Level*);
ActorClass* WorldSettingsClass();
ActorClass* sub_1404a7070();
void Unknown_141766e40(void* object, FDelegateHandle value);
void FMemoryFree(void* ptr);
void TArrayFloatResizeGrow(void* arr, int32 prevNum);
float Unknown_1404991c0(int32 start, int32 end, int32 value);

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
            int32 chunk = index / 65536;
            int32 offset = index % 65536;
            auto item = index < ObjectCount ? &ObjectChunks[chunk][offset] : nullptr;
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

static __forceinline void Release(ActorIterator& it)
{
    if (it.Initialized)
    {
        it.Initialized = false;
        Unknown_141766e40(it.State.World, it.State.Handle);
        if (it.State.Spawned.Data) FMemoryFree(it.State.Spawned.Data);
        if (it.State.Actors.Data) FMemoryFree(it.State.Actors.Data);
    }
}

namespace {
template <typename T>
struct LocalArray
{
    T* Data;
    int32 Num;
    int32 Max;
    __forceinline LocalArray() : Data(nullptr), Num(0), Max(0) {}
    __forceinline ~LocalArray()
    {
        if (Data)
            FMemoryFree(Data);
    }
    __forceinline void Add(const T& value)
    {
        int32 index = Num++;
        if (Num > Max)
            TArrayFloatResizeGrow(this, index);
        Data[index] = value;
    }
};
}

template <typename T>
static __forceinline void AddItem(TArray<T>& arr, const T& value)
{
    int32 index = arr.Num++;
    if (arr.Num > arr.Max)
    {
        TArrayFloatResizeGrow(&arr, index);
    }
    arr.Data[index] = value;
}

static __forceinline float InvLerpF(float from, float to, float value)
{
    if (value <= from)
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return value / to;
}

static __forceinline float InvLerpI(int32 from, int32 to, int32 value)
{
    if (from > to)
        return 1.0f - Unknown_1404991c0(to, from, value);
    if (value <= from)
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (float)(value - from) / (float)(to - from);
}

void ACepWeatherProfile::init()
{
    UWorld* world = ActorWorld(this);
    auto type = sub_1404a7070();
    alignas(ActorIterator) uint8 storage[sizeof(ActorIterator)];
    auto& it = *(ActorIterator*)storage;
    it.Flags = 0;
    it.Initialized = false;
    InitActorState(&it.State, world, type);
    it.Initialized = true;
    AdvanceActor(&it);
    while (!it.State.End)
    {
        Next(it);
    }
    Release(it);

    if (inited)
        return;

    if (baseAstralSettings)
        unknown_458 = 1;
    else
        unknown_458 = 2;
    for (int32 day = 0; day < yearDaysLen; ++day)
    {
        AddItem(sunDataSunrises, baseAstralSettings->sunHourCenter - baseAstralSettings->sunHours * 0.5f);
        AddItem(sunDataSunsets, baseAstralSettings->sunHourCenter + baseAstralSettings->sunHours * 0.5f);
        AddItem(seasonScheme, 0.0f);
        if (rootHandler)
        {
            auto airTempValue = rootHandler->myBaseAirProfile->airTemp;
            AddItem(seasonBasicTemperature, airTempValue);
            AddItem(seasonMinTemperature, rootHandler->myBaseAirProfile->airMinTemp);
            AddItem(seasonMaxTemperature, rootHandler->myBaseAirProfile->airMaxTemp);
        }
        else
        {
            AddItem(seasonBasicTemperature, 10.0f);
            AddItem(seasonMinTemperature, 5.0f);
            AddItem(seasonMaxTemperature, 15.0f);
        }
    }

    seasonsDefined = Seasons.Num;
    LocalArray<float> seasonLengths;
    LocalArray<float> seasonMargins;
    LocalArray<int32> seasonStarts;

    if (seasonsDefined > 0)
    {
        totalSeasonWage = 0.0f;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            Seasons.Data[i]->Unknown_140495860();
            totalSeasonWage += Seasons.Data[i]->lengthWage;
        }
        float scale = (float)yearDaysLen / totalSeasonWage;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            float len = scale * Seasons.Data[i]->lengthWage;
            seasonLengths.Add(len);
            seasonMargins.Add(Seasons.Data[i]->seasonMargin * 0.01f * len);
        }

        daysCounter = 0;
        float firstMargin = 0.0f;
        float lastMargin = 0.0f;
        int32 totalDays = 0;
        int32 startDay = 0;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            int32 lenDays = (int32)seasonLengths.Data[i];
            if (i == 0)
                firstMargin = seasonMargins.Data[i];
            if (i + 1 == seasonsDefined)
                lastMargin = seasonMargins.Data[i];
            seasonStarts.Add(startDay);
            if (lenDays > 0)
            {
                totalDays += lenDays;
                startDay += lenDays;
                for (int32 k = 0; k < lenDays; ++k)
                {
                    AddItem(seasonA, i);
                    AddItem(seasonB, i + 1);
                    AddItem(impactA, 0.0f);
                    AddItem(impactB, 1.0f);
                    AddItem(instabilityFactors, 0.0f);
                }
            }
        }

        if (firstMargin > 0.0f)
        {
            uint32 d = 0;
            float x;
            do
            {
                x = (float)(d + 1);
                float a = InvLerpF(0.0f, firstMargin, x);
                impactB.Data[d] = a;
                impactA.Data[d] = 1.0f - impactB.Data[d];
                ++d;
            } while (x < firstMargin);
        }

        int32 tailStart = (int32)((float)totalDays - lastMargin);
        for (int32 d = tailStart; d < totalDays; ++d)
        {
            float a = InvLerpI(tailStart, totalDays, d + 1);
            seasonA.Data[d] = 0;
            impactA.Data[d] = a;
            impactB.Data[d] = 1.0f - impactA.Data[d];
        }

        if (seasonsDefined >= 2)
        {
            for (int32 i = 0; i < seasonsDefined - 1; ++i)
            {
                int32 curM = (int32)seasonMargins.Data[i];
                int32 nextM = (int32)seasonMargins.Data[i + 1];
                int32 start = seasonStarts.Data[i + 1] - curM;
                int32 end = seasonStarts.Data[i + 1] + nextM;
                int32 span = end - start + 2;
                int32 idB = seasonB.Data[end - 1];
                int32 idA = seasonB.Data[start - 1];
                int32 mid = span / 2;
                for (int32 d = start, step = 1; d < end; ++d, ++step)
                {
                    float a = InvLerpI(0, span, step);
                    seasonA.Data[d] = idA;
                    seasonB.Data[d] = idB;
                    impactA.Data[d] = impactB.Data[d] - a;
                    impactB.Data[d] = a;
                    instabilityFactors.Data[d] = (mid >= step) ? InvLerpI(0, mid, step) : InvLerpI(span, mid, step);
                }
            }
        }

        for (int32 day = 0; day < yearDaysLen; ++day)
        {
            int32 idxA = seasonA.Data[day];
            int32 idxB = seasonB.Data[day];
            tempSeasonProfileA = idxA ? Seasons.Data[idxA - 1] : nullptr;
            tempSeasonProfileB = idxB ? Seasons.Data[idxB - 1] : nullptr;
            if (!tempSeasonProfileA)
            {
                tempAirProfileA = rootHandler->myBaseAirProfile;
                tempSeasonAstralA = baseAstralSettings;
            }
            else
            {
                tempAirProfileA = tempSeasonProfileA->airComp;
                tempSeasonAstralA = tempSeasonProfileA->astralSettingsComp ? tempSeasonProfileA->astralSettingsComp : baseAstralSettings;
            }
            if (!tempSeasonProfileB)
            {
                tempAirProfileB = rootHandler->myBaseAirProfile;
                tempSeasonAstralB = baseAstralSettings;
            }
            else
            {
                tempAirProfileB = tempSeasonProfileB->airComp;
                tempSeasonAstralB = tempSeasonProfileB->astralSettingsComp ? tempSeasonProfileB->astralSettingsComp : baseAstralSettings;
            }
            float wA = impactA.Data[day];
            float wB = impactB.Data[day];
            seasonBasicTemperature.Data[day] = wB * tempAirProfileB->airTemp + wA * tempAirProfileA->airTemp;
            seasonMinTemperature.Data[day] = wB * tempAirProfileB->airMinTemp + wA * tempAirProfileA->airMinTemp;
            seasonMaxTemperature.Data[day] = wB * tempAirProfileB->airMaxTemp + wA * tempAirProfileA->airMaxTemp;
            sunDataSunrises.Data[day] = (tempSeasonAstralA->sunHourCenter - tempSeasonAstralA->sunHours * 0.5f) * wA +
                                        (tempSeasonAstralB->sunHourCenter - tempSeasonAstralB->sunHours * 0.5f) * wB;
            auto sunHoursValue = tempSeasonAstralB->sunHours;
            sunDataSunsets.Data[day] = (tempSeasonAstralB->sunHourCenter + sunHoursValue * 0.5f) * wB +
                                       (tempSeasonAstralA->sunHourCenter + tempSeasonAstralA->sunHours * 0.5f) * wA;
            ++unknown_45c;
        }
        unknown_45c = 0;
        tempTest = true;
    }

    inited = true;
}
