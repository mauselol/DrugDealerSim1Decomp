// address: 0x140496ec0
// name: UCepWeatherComponent::init
// attempt: 183 of 8240 bytes right, 34 of 1851 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_14027e480 = 0x14027e480
// uses: Unknown_1402ff420 = 0x1402ff420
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
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141766e40 = 0x141766e40
// uses: __imp_rand = 0x141ea38b0
// uses: sub_1404a7070 = 0x1404a7070
// uses: sub_1402e0ad0 = 0x1402e0ad0
// uses: sub_1402e14f0 = 0x1402e14f0
// uses: sub_141280b00 = 0x141280b00
#include "types/UCepWeatherComponent.h"
#include "types/USeasonAstralComponent.h"
#include "types/ASeasonProfile.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"
#include "types/UAirComponent.h"

struct FDelegateHandle { uint64 ID; };

struct FActorIterator
{
    int32 Flags;
    uint8 Pad04[4];
    void* World;
    void** ObjectArray;
    int32 ObjectArrayNum;
    int32 Pad2C;
    int32 Index;
    bool bReachedEnd;
    uint8 Pad35[3];
    int32 Consumed;
    uint8 Pad3C[4];
    void* CurrentObject;
    void** DynamicArray;
    int32 DynamicArrayNum;
    uint8 Pad54[12];
    FDelegateHandle Handle;
    bool bActive;
    uint8 Pad69[7];
};

struct FSeasonRange
{
    int32 StartDay;
    int32 EndDay;
    int32 MidDay;
    int32 Length;
};

void TArrayFloatResizeGrow(TArray<float>* arr, int32 prevNum);
void Unknown_14027e480(TArray<bool>* arr, int32 prevNum);
void Unknown_1402ff420(void* arr, int32 prevNum);
float LockpickRangeFactor(float min, float max, float amount);
void Unknown_14048bb20(TArray<FSeasonRange>* arr, int32 prevNum);
void TArray16ResizeShrink(TArray<FSeasonRange>* arr, int32 newMax);
float Lerp(float from, float to, float amount);
float Unknown_1404991c0(int32 start, int32 end, int32 value);
void FMemoryFree(void* memory);
void Unknown_141766e40(void* object, FDelegateHandle value);
extern "C" int32 (__cdecl *__imp_rand)();

void* sub_1404a7070();
void sub_1402e0ad0(void* iter, void* world, void* cls);
void sub_1402e14f0(void* iter);
void* sub_141280b00(void* outer);

static inline void SetOrAddFloat(TArray<float>& arr, int32 index, float value)
{
    if (arr.Num > 0)
    {
        arr.Data[index] = value;
    }
    else
    {
        int32 prev = arr.Num++;
        if (arr.Num > arr.Max)
            TArrayFloatResizeGrow(&arr, prev);
        arr.Data[prev] = value;
    }
}

static inline void SetOrAddBool(TArray<bool>& arr, int32 index, bool value)
{
    if (arr.Num > 0)
    {
        arr.Data[index] = value;
    }
    else
    {
        int32 prev = arr.Num++;
        if (arr.Num > arr.Max)
            Unknown_14027e480(&arr, prev);
        arr.Data[prev] = value;
    }
}

static inline void SetOrAddInt(TArray<int32>& arr, int32 index, int32 value)
{
    if (arr.Num > 0)
    {
        arr.Data[index] = value;
    }
    else
    {
        int32 prev = arr.Num++;
        if (arr.Num > arr.Max)
            TArrayFloatResizeGrow(reinterpret_cast<TArray<float>*>(&arr), prev);
        arr.Data[prev] = value;
    }
}

static inline void AddFloat(TArray<float>& arr, float value)
{
    int32 prev = arr.Num++;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(&arr, prev);
    arr.Data[prev] = value;
}

static inline void AddInt(TArray<int32>& arr, int32 value)
{
    int32 prev = arr.Num++;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(reinterpret_cast<TArray<float>*>(&arr), prev);
    arr.Data[prev] = value;
}

static inline bool IsA_Season(void* obj, void* cls)
{
    if (!obj)
        return false;
    uint8* objCls = *reinterpret_cast<uint8**>(static_cast<uint8*>(obj) + 0x10);
    uint8* target = static_cast<uint8*>(cls) + 0x88;
    int32 idx = *reinterpret_cast<int32*>(target + 8);
    if (idx <= *reinterpret_cast<int32*>(objCls + 0x90))
    {
        uint8** tree = *reinterpret_cast<uint8***>(objCls + 0x88);
        return tree[idx] == target;
    }
    return false;
}

void UCepWeatherComponent::init()
{
    if (inited == true)
    {
        if (seasonClouds.Num != 0)
            return;
        inited = false;
    }
    else if (inited)
    {
        return;
    }

    *reinterpret_cast<int32*>(unknown_390) = baseAstralSettings ? 1 : 2;

    for (int32 day = 0; day < yearDaysLen; ++day)
    {
        float halfHours = baseAstralSettings->sunHours * 0.5f;
        SetOrAddFloat(sunDataSunrises, day, baseAstralSettings->sunHourCenter - halfHours);
        SetOrAddFloat(sunDataSunsets, day, baseAstralSettings->sunHourCenter + halfHours);
        SetOrAddFloat(sunDataNoons, day, baseAstralSettings->sunHourCenter);
        SetOrAddFloat(sunOrbitData, day, baseAstralSettings->orbitToSurfaceAngle);
        SetOrAddFloat(sunOrbitDistanceData, day, baseAstralSettings->baseDistance);

        SetOrAddFloat(seasonBasicTemperature, day, 0.0f);
        SetOrAddFloat(seasonMinTemperature, day, 0.0f);
        SetOrAddFloat(seasonMaxTemperature, day, 0.0f);
        SetOrAddFloat(seasonRainChance, day, 0.0f);
        SetOrAddFloat(seasonCalcRainChance, day, 0.0f);
        SetOrAddFloat(seasonRainDensity, day, 0.0f);
        SetOrAddFloat(seasonCloudsDayLogs, day, 0.0f);
        SetOrAddFloat(seasonStormChance, day, 0.0f);
        SetOrAddBool(seasonRainSet, day, false);
        SetOrAddBool(seasonFogSet, day, false);
        SetOrAddFloat(seasonRainStartHour, day, 0.0f);
        SetOrAddFloat(seasonRainEndHour, day, 0.0f);
        SetOrAddFloat(seasonFogDensity, day, 0.0f);
        SetOrAddFloat(seasonRainDensityA, day, 0.0f);
        SetOrAddFloat(seasonRainDensityB, day, 0.0f);
        SetOrAddFloat(seasonStormLength, day, 0.0f);
        SetOrAddFloat(seasonStormOffset, day, 0.0f);
    }

    if (rootHandler)
        rootHandler->ReInitLoggers();

    TArray<ASeasonProfile*> foundSeasons;
    foundSeasons.Data = nullptr;
    foundSeasons.Num = 0;
    foundSeasons.Max = 0;

    void* world = sub_141280b00(this);
    FActorIterator it;
    it.Flags = 0;
    it.bActive = false;
    sub_1402e0ad0(&it.World, world, sub_1404a7070());
    it.bActive = true;
    sub_1402e14f0(&it);
    while (!it.bReachedEnd)
    {
        void* obj = it.CurrentObject;
        if (IsA_Season(obj, sub_1404a7070()))
        {
            ASeasonProfile* sp = static_cast<ASeasonProfile*>(obj);
            int32 prev = foundSeasons.Num++;
            if (foundSeasons.Num > foundSeasons.Max)
                Unknown_1402ff420(&foundSeasons, prev);
            foundSeasons.Data[prev] = sp;
        }
        sub_1402e14f0(&it);
    }
    if (it.bActive)
    {
        it.bActive = false;
        Unknown_141766e40(it.World, it.Handle);
        if (it.DynamicArray)
            FMemoryFree(it.DynamicArray);
        if (it.ObjectArray)
            FMemoryFree(it.ObjectArray);
    }

    TArray<FSeasonRange> ranges;
    ranges.Data = nullptr;
    ranges.Num = 0;
    ranges.Max = 0;

    TArray<int32> tempOrder;
    tempOrder.Data = nullptr;
    tempOrder.Num = 0;
    tempOrder.Max = 0;

    totalSeasonWage = 0.0f;
    for (int32 i = 0; i < foundSeasons.Num; ++i)
    {
        ASeasonProfile* sp = foundSeasons.Data[i];
        int32 prev = Seasons.Num++;
        if (Seasons.Num > Seasons.Max)
            Unknown_1402ff420(&Seasons, prev);
        Seasons.Data[prev] = sp;
        totalSeasonWage += sp->lengthWage;
    }

    seasonsDefined = Seasons.Num;
    if (seasonsDefined > 0)
    {
        int32 curDay = 0;
        for (int32 i = 0; i < seasonsDefined; ++i)
        {
            ASeasonProfile* sp = Seasons.Data[i];
            sp->Unknown_140495860();
            int32 len = static_cast<int32>(sp->lengthWage / totalSeasonWage * static_cast<float>(yearDaysLen));
            if (i == seasonsDefined - 1)
                len = yearDaysLen - curDay;
            FSeasonRange range;
            range.StartDay = curDay;
            range.EndDay = curDay + len - 1;
            range.MidDay = curDay + len / 2;
            range.Length = len;
            int32 prev = ranges.Num++;
            if (ranges.Num > ranges.Max)
                Unknown_14048bb20(&ranges, prev);
            ranges.Data[prev] = range;
            curDay += len;
        }

        if (ranges.Num > 0)
            TArray16ResizeShrink(&ranges, ranges.Num);

        for (int32 day = 0; day < yearDaysLen; ++day)
        {
            int32 sA = 0;
            int32 sB = 0;
            for (int32 i = 0; i < ranges.Num; ++i)
            {
                if (day >= ranges.Data[i].StartDay && day <= ranges.Data[i].EndDay)
                {
                    sA = i;
                    sB = (day >= ranges.Data[i].MidDay) ? ((i + 1) % seasonsDefined) : ((i - 1 + seasonsDefined) % seasonsDefined);
                    break;
                }
            }
            float impA = Unknown_1404991c0(ranges.Data[sA].StartDay, ranges.Data[sA].MidDay, day);
            float impB = Unknown_1404991c0(ranges.Data[sA].MidDay, ranges.Data[sA].EndDay, day);
            float instab = Unknown_1404991c0(ranges.Data[sB].StartDay, ranges.Data[sB].EndDay, day);
            SetOrAddInt(seasonA, day, sA);
            SetOrAddInt(seasonB, day, sB);
            SetOrAddFloat(impactA, day, impA);
            SetOrAddFloat(impactB, day, impB);
            SetOrAddFloat(instabilityFactors, day, instab);

            float sunR = LockpickRangeFactor(0.0f, 24.0f, impA);
            float tempMin = Lerp(0.0f, 30.0f, impA);
            float tempMax = Lerp(0.0f, 40.0f, impB);
            float rainCh = Lerp(0.0f, 1.0f, instab);
            seasonMinTemperature.Data[day] = tempMin;
            seasonMaxTemperature.Data[day] = tempMax;
            seasonRainChance.Data[day] = rainCh;
            sunDataSunrises.Data[day] = sunR;

            int32 r = __imp_rand();
            if (day < seasonClouds.Num && seasonClouds.Data[day])
            {
                seasonClouds.Data[day]->SetValueByIndex(0, static_cast<float>(r % 100) * 0.01f);
                seasonClouds.Data[day]->EndCommitSession(0.0f, false);
            }
        }

        int32 passes = 3;
        int32 passIdx = 0;
        int32 dayIdx = 0;
        while (passes > 0)
        {
            if (passIdx < 2)
            {
                int32 r = __imp_rand();
                Unknown_14048e7d0(dayIdx);
                if (r % 2 == 0)
                    Unknown_14048e7d0(dayIdx);
                --passes;
            }
            else
            {
                if (seasonCalcRainChance.Data[dayIdx] < 0.01f)
                    seasonCalcRainChance.Data[dayIdx] = 0.01f;
                else
                    seasonCalcRainChance.Data[dayIdx] *= 0.5f;
            }
            ++dayIdx;
            if (dayIdx == yearDaysLen)
            {
                ++passIdx;
                dayIdx = 0;
            }
        }

        *reinterpret_cast<int32*>(unknown_390 + 4) = 0;
        tempTest = true;
    }
    else
    {
        for (int32 i = 0; i < yearDaysLen; ++i)
        {
            AddInt(seasonA, 0);
            AddInt(seasonB, 0);
            AddFloat(impactA, 0.0f);
            AddFloat(impactB, 1.0f);
            AddFloat(instabilityFactors, 0.0f);
        }
    }

    inited = true;
    if (tempOrder.Data)
        FMemoryFree(tempOrder.Data);
    if (ranges.Data)
        FMemoryFree(ranges.Data);
    if (foundSeasons.Data)
        FMemoryFree(foundSeasons.Data);
}
