// address: 0x140496ec0
// name: UCepWeatherComponent::init
// attempt: 1184 of 8240 bytes right, 1083 of 1851 instructions match
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_14027e480 = 0x14027e480
// uses: InitActorState = 0x1402e0ad0
// uses: AdvanceActor = 0x1402e14f0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: TArrayFloatResizeTo = 0x140328650
// uses: UDayConditionsLogger_UE::EndCommitSession = 0x140474ae0
// uses: LockpickRangeFactor = 0x140483820
// uses: AWorldTimeAndConditions::ReInitLoggers = 0x140485c80
// uses: Unknown_14048bb20 = 0x14048bb20
// uses: TArray16ResizeShrink = 0x14048bc50
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
// uses: UCepWeatherComponent::Unknown_14048e7d0 = 0x14048e7d0
// uses: ASeasonProfile::Unknown_140495860 = 0x140495860
// uses: Lerp = 0x140495e80
// uses: Unknown_1404991c0 = 0x1404991c0
// uses: sub_1404a7070 = 0x1404a7070
// uses: FMemoryFree = 0x1404ec100
// uses: LevelOuter = 0x1405b20f0
// uses: GetActorLevel = 0x141187090
// uses: GetWorldFromOwner = 0x141280b00
// uses: ActiveCollection = 0x14175d1a0
// uses: Unknown_141766e40 = 0x141766e40
// uses: WorldSettingsClass = 0x1418aeb10
// uses: FMemoryMove = 0x141e3e34a
// uses: memset = 0x141e3e350
// uses: __imp_rand = 0x141ea38b0
// uses: ObjectChunks = 0x142eee4a0
// uses: ObjectCount = 0x142eee4b4
#include "types/UCepWeatherComponent.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/ASeasonProfile.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UAirComponent.h"
#include "types/USeasonAstralComponent.h"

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
struct ActorIterator
{
    uint32 Flags;
    // The iterator holds an optional FActorIteratorState.
    alignas(ActorState) uint8 Storage[sizeof(ActorState)];
    bool Initialized;
};

static inline ActorState& State(ActorIterator& it)
{
    return *reinterpret_cast<ActorState*>(it.Storage);
}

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
UWorld* GetWorldFromOwner(UCepWeatherComponent* component);
void Unknown_14027e480(void* arr, int32 prevNum);
void Unknown_1402ff420(void* arr, int32 prevNum);
void TArrayFloatResizeTo(void* arr, int32 newMax, int32 prevMax);
struct FElem16;
void Unknown_14048bb20(TArray<FElem16>* arr);
void TArray16ResizeShrink(TArray<FElem16>* arr);
void* FMemoryMove(void* dst, const void* src, uint64 size);
extern "C" void* memset(void* dst, int32 value, uint64 size);
float LockpickRangeFactor(float low, float middle, float high, float value, float bonus);
float Lerp(float from, float to, float amount);
extern "C" __declspec(dllimport) int32 rand();

static inline bool IsA(Actor* actor, ActorClass* type)
{
    auto& chain = actor->Class->Chain;
    auto& target = type->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target;
}

static inline ASeasonProfile* CastSeason(Actor* actor)
{
    return actor && IsA(actor, sub_1404a7070()) ? reinterpret_cast<ASeasonProfile*>(actor) : nullptr;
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

static inline ObjectItem* GetObjectPtr(int32 index)
{
    constexpr int32 elementsPerChunk = 64 * 1024;
    int32 offset = index - (index / elementsPerChunk) * elementsPerChunk;
    return &ObjectChunks[index / elementsPerChunk][offset];
}

static inline bool IsPendingKill(Actor* actor)
{
    int32 index = actor->Index;
    auto item = index < ObjectCount ? GetObjectPtr(index) : nullptr;
    // NOTE: the game assumes a valid object index when checking pending kill.
    return (item->Flags >> 29) & 1;
}

static __forceinline void Next(ActorIterator& it)
{
    auto& state = State(it);
    UWorld* world = state.World;
    for (int32 i = state.Index + 1; i < state.Actors.Num + state.Spawned.Num; ++i)
    {
        Actor* actor;
        if (i < state.Actors.Num)
            actor = state.Actors.Data[i];
        else
            actor = state.Spawned.Data[i - state.Actors.Num];
        ++state.Considered;
        if (!actor) continue;
        auto level = GetActorLevel(actor);
        if (!level) continue;
        bool skipPendingKill = it.Flags & 1;
        if (skipPendingKill && IsPendingKill(actor)) continue;
        bool onlySelected = (it.Flags >> 1) & 1;
        if (onlySelected && !Unknown_1402396a0(actor)) continue;
        bool onlyActiveLevels = (it.Flags >> 2) & 1;
        if (onlyActiveLevels && !ActiveLevel(level)) continue;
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
        auto& state = State(it);
        Unknown_141766e40(state.World, state.Handle);
        if (state.Spawned.Data) FMemoryFree(state.Spawned.Data);
        if (state.Actors.Data) FMemoryFree(state.Actors.Data);
    }
}

template <typename T>
static __forceinline void AddItem(TArray<T>& arr, const T& value)
{
    int32 index = arr.Num++;
    if (arr.Num > arr.Max)
    {
        if (sizeof(T) == 8)
            Unknown_1402ff420(&arr, index);
        else
            TArrayFloatResizeGrow(&arr, index);
    }
    arr.Data[index] = value;
}

static __forceinline void AddZeroed(TArray<bool>& arr)
{
    int32 index = arr.Num++;
    if (arr.Num > arr.Max)
        Unknown_14027e480(&arr, index);
    memset(arr.Data + index, 0, sizeof(bool));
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
        if (Data) FMemoryFree(Data);
    }
    __forceinline void Add(const T& value)
    {
        int32 index = Num++;
        if (Num > Max)
        {
            if (sizeof(T) == 8)
                Unknown_1402ff420(this, index);
            else
                TArrayFloatResizeGrow(this, index);
        }
        Data[index] = value;
    }
};
}

static __forceinline void SetGroupCount(TArray<TArray<int32>>& groups, int32 count)
{
    if (count < groups.Num)
    {
        int32 removed = groups.Num - count;
        auto group = groups.Data + count;
        while (removed)
        {
            if (group->Data) FMemoryFree(group->Data);
            ++group;
            --removed;
        }
        groups.Num = count;
        TArray16ResizeShrink(reinterpret_cast<TArray<FElem16>*>(&groups));
    }
    else if (count > groups.Num)
    {
        int32 first = groups.Num;
        groups.Num = count;
        if (count > groups.Max)
            Unknown_14048bb20(reinterpret_cast<TArray<FElem16>*>(&groups));
        memset(groups.Data + first, 0, (count - first) * sizeof(TArray<int32>));
    }
}

static __forceinline float InvLerpF(float from, float to, float value)
{
    if (value <= from)
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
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

static inline float Sunrise(const USeasonAstralComponent* settings)
{
    return settings->sunHourCenter - settings->sunHours * 0.5f;
}

static inline float Sunset(const USeasonAstralComponent* settings)
{
    return settings->sunHours * 0.5f + settings->sunHourCenter;
}

static inline float RandomCloudLevel(float center, float spread, float minimum)
{
    float high = center + spread;
    float low = center - spread;
    if (low < minimum)
    {
        high += minimum - low;
        low = minimum;
        if (high > 2.5f)
            high = 2.5f;
    }
    if (high > 2.5f)
    {
        // NOTE: the game adjusts only the lower limit in this branch.
        low -= high - 2.5f;
        if (low < minimum)
            low = minimum;
    }
    return low + (float)rand() * (1.0f / 32767.0f) * (high - low);
}

void UCepWeatherComponent::init()
{
    if (inited == true && seasonClouds.Num == 0)
        inited = false;
    if (inited)
        return;

    // The solved destructor uses this byte block to reach the array at 0x398.
    static_assert(offsetof(UCepWeatherComponent, unknown_390) == 0x390, "layout");
    *reinterpret_cast<int32*>(unknown_390) = baseAstralSettings ? 1 : 2;
    for (int32 day = 0; day < yearDaysLen; ++day)
    {
        if (sunDataSunrises.Num <= day)
            AddItem(sunDataSunrises, Sunrise(baseAstralSettings));
        else
            sunDataSunrises.Data[day] = Sunrise(baseAstralSettings);
        if (sunDataSunsets.Num <= day)
            AddItem(sunDataSunsets, Sunset(baseAstralSettings));
        else
            sunDataSunsets.Data[day] = Sunset(baseAstralSettings);
        float noon = baseAstralSettings->sunHourCenter;
        if (sunDataNoons.Num <= day) AddItem(sunDataNoons, noon);
        else sunDataNoons.Data[day] = noon;
        float angle = baseAstralSettings->orbitToSurfaceAngle;
        if (sunOrbitData.Num <= day) AddItem(sunOrbitData, angle);
        else sunOrbitData.Data[day] = angle;
        float distance = baseAstralSettings->baseDistance;
        if (sunOrbitDistanceData.Num <= day) AddItem(sunOrbitDistanceData, distance);
        else sunOrbitDistanceData.Data[day] = distance;
        if (seasonScheme.Num <= day) AddItem(seasonScheme, 0.0f);
        else seasonScheme.Data[day] = 0.0f;
        if (seasonRainSet.Num <= day) AddZeroed(seasonRainSet);
        else seasonRainSet.Data[day] = false;
        if (seasonFogSet.Num <= day) AddZeroed(seasonFogSet);
        else seasonFogSet.Data[day] = false;
        if (seasonRainStartHour.Num <= day) AddItem(seasonRainStartHour, 0.0f);
        else seasonRainStartHour.Data[day] = 0.0f;
        if (seasonRainEndHour.Num <= day) AddItem(seasonRainEndHour, 0.0f);
        else seasonRainEndHour.Data[day] = 0.0f;
        if (seasonRainDensityA.Num <= day) AddItem(seasonRainDensityA, 0.0f);
        else seasonRainDensityA.Data[day] = 0.0f;
        if (seasonRainDensityB.Num <= day) AddItem(seasonRainDensityB, 0.0f);
        else seasonRainDensityB.Data[day] = 0.0f;
        if (seasonStormLength.Num <= day) AddItem(seasonStormLength, 0.0f);
        else seasonStormLength.Data[day] = 0.0f;
        if (seasonStormOffset.Num <= day) AddItem(seasonStormOffset, 0.0f);
        else seasonStormOffset.Data[day] = 0.0f;

        // NOTE: the game calls this on every day, before testing rootHandler.
        rootHandler->ReInitLoggers();
        AddItem(seasonFogDensity, 0.0f);
        if (rootHandler)
        {
            AddItem(seasonBasicTemperature, rootHandler->myBaseAirProfile->airTemp);
            AddItem(seasonMinTemperature, rootHandler->myBaseAirProfile->airMinTemp);
            AddItem(seasonMaxTemperature, rootHandler->myBaseAirProfile->airMaxTemp);
            AddItem(seasonRainChance, rootHandler->myBaseAirProfile->rainChance);
            AddItem(seasonCalcRainChance, rootHandler->myBaseAirProfile->rainChance);
            AddItem(seasonRainDensity, rootHandler->myBaseAirProfile->rainDensity);
            AddItem(seasonStormChance, rootHandler->myBaseAirProfile->stormChance);
        }
        else
        {
            AddItem(seasonBasicTemperature, 10.0f);
            AddItem(seasonMinTemperature, 5.0f);
            AddItem(seasonMaxTemperature, 15.0f);
            AddItem(seasonRainChance, 0.0f);
            AddItem(seasonCalcRainChance, 0.0f);
            AddItem(seasonRainDensity, 0.0f);
            AddItem(seasonStormChance, 0.0f);
        }
    }

    seasonsDefined = Seasons.Num;
    LocalArray<float> seasonLengths;
    LocalArray<float> seasonMargins;
    LocalArray<int32> seasonStarts;
    int32 totalDays = 0;
    int32 startDay = 0;
    if (!seasonsDefined)
    {
        LocalArray<Actor*> actors;
        auto type = sub_1404a7070();
        UWorld* world = unknown_0e8 ? unknown_0e8 : GetWorldFromOwner(this);
        ActorIterator it;
        it.Flags = 0;
        it.Initialized = false;
        InitActorState(&State(it), world, type);
        it.Initialized = true;
        AdvanceActor(&it);
        while (!State(it).End)
        {
            Actor* actor = State(it).Current;
            actors.Add(actor);
            Next(it);
        }
        Release(it);

        seasonsDefined = actors.Num;
        if (seasonsDefined > 0)
        {
            LocalArray<int32> indices;
            auto found = actors.Data;
            int32 highest = 0;
            for (int32 i = 0; i < seasonsDefined; ++i)
            {
                auto profile = CastSeason(found[i]);
                if (highest < profile->worldIndex)
                    highest = profile->worldIndex;
                indices.Add(profile->worldIndex);
            }

            TArray<TArray<int32>> groups = {};
            SetGroupCount(groups, highest + 1);
            // NOTE: the game appends additional empty groups after sizing the array.
            for (int32 i = 0; i < highest; ++i)
            {
                int32 index = groups.Num++;
                if (groups.Num > groups.Max)
                    Unknown_14048bb20(reinterpret_cast<TArray<FElem16>*>(&groups));
                groups.Data[index] = {};
            }
            auto byIndex = groups.Data;
            for (int32 i = 0; i < seasonsDefined; ++i)
                AddItem(byIndex[indices.Data[i]], i);

            // NOTE: repeated world indices cause the entire group to be appended again.
            for (int32 i = 0; i < seasonsDefined; ++i)
            {
                const auto& group = byIndex[indices.Data[i]];
                TArray<int32> copy;
                copy.Data = nullptr;
                int32 count = group.Num;
                const int32* source = group.Data;
                copy.Num = count;
                if (!count)
                    copy.Max = 0;
                else
                {
                    TArrayFloatResizeTo(&copy, count, 0);
                    FMemoryMove(copy.Data, source, count * sizeof(int32));
                }
                auto members = copy.Data;
                if (copy.Num > 0)
                {
                    int32 remaining = copy.Num;
                    const int32* member = members;
                    do
                    {
                        AddItem(Seasons, CastSeason(found[*member]));
                        ++member;
                    } while (--remaining);
                }
                if (members) FMemoryFree(members);
            }
            for (int32 i = 0; i != groups.Num; ++i)
                if (byIndex[i].Data) FMemoryFree(byIndex[i].Data);
            if (groups.Data) FMemoryFree(groups.Data);
        }
    }

    if (seasonsDefined > 0)
    {
        totalSeasonWage = 0.0f;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            auto profile = Seasons.Data[i];
            profile->Unknown_140495860();
            totalSeasonWage += profile->lengthWage;
        }
        float scale = (float)yearDaysLen / totalSeasonWage;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            auto profile = Seasons.Data[i];
            float len = scale * profile->lengthWage;
            seasonLengths.Add(len);
            seasonMargins.Add(profile->seasonMargin * 0.01f * len);
        }

        auto margins = seasonMargins.Data;
        auto lengths = seasonLengths.Data;
        daysCounter = 0;
        float firstMargin = 0.0f;
        float lastMargin = 0.0f;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            float margin = margins[i];
            int32 lenDays = (int32)lengths[i];
            if (i == 0)
                firstMargin = margin;
            if (i + 1 == seasonsDefined)
                lastMargin = margin;
            seasonStarts.Add(startDay);
            for (int32 k = 0; k < lenDays; ++k)
            {
                AddItem(seasonA, i);
                AddItem(seasonB, i + 1);
                AddItem(impactA, 0.0f);
                AddItem(impactB, 1.0f);
                AddItem(instabilityFactors, 0.0f);
                ++totalDays;
                ++startDay;
            }
        }

        auto starts = seasonStarts.Data;
        for (int32 d = 0; d < firstMargin; ++d)
        {
            impactB.Data[d] = InvLerpF(0.0f, firstMargin, (float)(d + 1));
            impactA.Data[d] = 1.0f - impactB.Data[d];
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
                int32 boundary = starts[i + 1];
                int32 currentMargin = (int32)margins[i];
                int32 nextMargin = (int32)margins[i + 1];
                int32 start = boundary - currentMargin;
                int32 end = boundary + nextMargin;
                int32 span = end - start + 2;
                int32 idA = seasonB.Data[start - 1];
                int32 idB = seasonB.Data[end - 1];
                int32 mid = span / 2;
                for (int32 d = start, step = 1; d < end; ++d, ++step)
                {
                    float a = InvLerpI(0, span, step);
                    seasonA.Data[d] = idA;
                    seasonB.Data[d] = idB;
                    impactA.Data[d] = impactB.Data[d] - a;
                    impactB.Data[d] = a;
                    if (mid < step)
                        instabilityFactors.Data[d] = InvLerpI(span, mid, step);
                    else
                        instabilityFactors.Data[d] = InvLerpI(0, mid, step);
                }
            }
        }

        float rainTotal = 0.0f;
        for (int32 day = 0; day < yearDaysLen; ++day)
        {
            int32 idxA = seasonA.Data[day];
            int32 idxB = seasonB.Data[day];
            tempSeasonProfileA = idxA == 0 ? nullptr : Seasons.Data[idxA - 1];
            tempSeasonProfileB = idxB == 0 ? nullptr : Seasons.Data[idxB - 1];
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
            seasonBasicTemperature.Data[day] = wA * tempAirProfileA->airTemp + wB * tempAirProfileB->airTemp;
            seasonMinTemperature.Data[day] = wA * tempAirProfileA->airMinTemp + wB * tempAirProfileB->airMinTemp;
            seasonMaxTemperature.Data[day] = wA * tempAirProfileA->airMaxTemp + wB * tempAirProfileB->airMaxTemp;
            seasonRainChance.Data[day] = wA * tempAirProfileA->rainChance + wB * tempAirProfileB->rainChance;
            seasonCalcRainChance.Data[day] = seasonRainChance.Data[day];
            seasonRainDensity.Data[day] = wA * tempAirProfileA->rainDensity + wB * tempAirProfileB->rainDensity;
            seasonRainDensityA.Data[day] = tempAirProfileA->rainDensity;
            seasonRainDensityB.Data[day] = tempAirProfileB->rainDensity;
            seasonStormChance.Data[day] = wA * tempAirProfileA->stormChance + wB * tempAirProfileB->stormChance;
            rainTotal += seasonRainChance.Data[day];

            sunDataSunrises.Data[day] = Sunrise(tempSeasonAstralB) * wB + Sunrise(tempSeasonAstralA) * wA;
            sunDataSunsets.Data[day] = Sunset(tempSeasonAstralB) * wB + Sunset(tempSeasonAstralA) * wA;
            sunDataNoons.Data[day] = wA * tempSeasonAstralA->sunHourCenter + wB * tempSeasonAstralB->sunHourCenter;
            sunOrbitData.Data[day] = wA * tempSeasonAstralA->orbitToSurfaceAngle + wB * tempSeasonAstralB->orbitToSurfaceAngle;
            sunOrbitDistanceData.Data[day] = wA * tempSeasonAstralA->baseDistance + wB * tempSeasonAstralB->baseDistance;

            auto clouds = rootHandler->seasonClouds.Data[day];
            float start = 0.0f;
            if (day > 0)
            {
                auto previous = rootHandler->seasonClouds.Data[day - 1];
                start = previous->vals.Data[previous->markupsPerHour * previous->hoursCount - 1];
            }
            // NOTE: the game clears the start value for any nonnegative input.
            if (start >= 0.0f)
                clouds->startCommitVal = 0.0f;
            clouds->commitingMode = true;
            clouds->lastWriteIndex = -1;
            clouds->firstCommitIndex = -1;
            for (int32 i = 0; i < clouds->markupsPerHour * clouds->hoursCount; i += clouds->commitJumps)
            {
                float hour = i * clouds->markupHourStep;
                float minimum = 0.1f;
                float heat = InvLerpF(10.0f, 35.0f, seasonBasicTemperature.Data[day]) * 0.5f;
                if (hour > sunDataSunrises.Data[day] && hour < sunDataSunsets.Data[day])
                {
                    float sun = LockpickRangeFactor(sunDataSunrises.Data[day], sunDataNoons.Data[day],
                                                    sunDataSunsets.Data[day], hour, 0.0f);
                    minimum = Lerp(0.1f, 0.35f, sun);
                }
                float rain = seasonCalcRainChance.Data[day];
                float factor = rain * 0.5f + (0.5f - heat);
                float center;
                if (rain <= 0.3)
                    center = Lerp(minimum, 1.5f, InvLerpF(0.0f, 0.3f, factor));
                else
                    center = Lerp(minimum + 0.7f, 2.1f, InvLerpF(0.3f, 1.0f, factor));
                float spread = Lerp(0.3f, 0.6f, instabilityFactors.Data[day] * 1.25f);
                clouds->SetValueByIndex(i, RandomCloudLevel(center, spread, minimum));
            }
            // The game counts both passes over the cloud loggers at 0x394.
            ++*reinterpret_cast<int32*>(unknown_390 + 4);
        }

        for (int32 day = 0; day < yearDaysLen; ++day)
        {
            auto clouds = rootHandler->seasonClouds.Data[day];
            int32 next = day + 1 == yearDaysLen ? 0 : day + 1;
            tempDebProgress = rootHandler->seasonClouds.Data[next]->vals.Data[0];
            clouds->EndCommitSession(tempDebProgress, true);
            ++*reinterpret_cast<int32*>(unknown_390 + 4);
        }

        int32 rainyDays = 0;
        if (rainTotal > 0.0f && rainTotal < 1.0f)
            rainyDays = 1;
        else if (rainTotal >= 1.0f)
            rainyDays = (int32)rainTotal;
        if (rainyDays > 0)
        {
            if (rainyDays >= yearDaysLen)
            {
                for (int32 day = 0; day < yearDaysLen; ++day)
                    Unknown_14048e7d0(day);
            }
            else
            {
                int32 day = 0;
                int32 passes = 0;
                while (rainyDays > 0)
                {
                    if (!seasonRainSet.Data[day])
                    {
                        float chance = seasonCalcRainChance.Data[day];
                        if (chance > 0.0f)
                        {
                            if ((float)rand() * (1.0f / 32767.0f) * 10000.0f < chance * 10000.0f)
                            {
                                Unknown_14048e7d0(day);
                                --rainyDays;
                            }
                            else
                                seasonCalcRainChance.Data[day] *= 1.1f;
                        }
                        else if (passes >= 2)
                            seasonCalcRainChance.Data[day] = 0.01f;
                    }
                    if (++day == yearDaysLen)
                    {
                        ++passes;
                        day = 0;
                    }
                }
            }
        }
        *reinterpret_cast<int32*>(unknown_390 + 4) = 0;
        tempTest = true;
    }
    else
    {
        for (int32 day = 0; day < yearDaysLen; ++day)
        {
            AddItem(seasonA, 0);
            AddItem(seasonB, 0);
            AddItem(impactA, 0.0f);
            AddItem(impactB, 1.0f);
            AddItem(instabilityFactors, 0.0f);
        }
    }

    inited = true;
}
