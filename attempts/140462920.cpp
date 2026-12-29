// address: 0x140462920
// name: AWorldTimeAndConditions_Constructor
// attempt: 179 of 3084 bytes right, 95 of 722 instructions match
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: Unknown_1402399d0 = 0x1402399d0
// uses: Unknown_140246ed0 = 0x140246ed0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: UDayConditionsLogger_UE::ClassInit = 0x140470ac0
// uses: UAirComponent_StaticClass = 0x140499b90
// uses: sub_14049e120 = 0x14049e120
// uses: sub_14049e910 = 0x14049e910
// uses: Unknown_1404b80a0 = 0x1404b80a0
// uses: sub_1404afc20 = 0x1404afc20
// uses: sub_1404b05b0 = 0x1404b05b0
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Malloc = 0x1404f6660
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141174200 = 0x141174200
// uses: Unknown_141881340 = 0x141881340
// uses: FMemoryMove = 0x141e3e34a
// uses: VTable_141fa4ca8 = 0x141fa4ca8
#include "types/AWorldTimeAndConditions.h"
#include "types/UDayConditionsLogger_UE.h"

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa4ca8;
void* FMemory_Malloc(uint64 size, uint32 alignment);
void FMemoryFree(void* ptr);
void* FMemoryMove(void* dst, const void* src, uint64 size);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* Unknown_141881340();
void* UAirComponent_StaticClass();
void* sub_14049e120();
void* sub_1404b05b0();
void* sub_1404afc20();
void* sub_14049e910();
void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void Unknown_1402399d0(wchar_t* dst, int32 dstLen, const char* src, int32 srcLen, wchar_t fallback);
void Unknown_1404b80a0(FString* out, int32 value);
void Unknown_140246ed0(TArray<wchar_t>* arr, int32 newMax);
void Unknown_1402ff420(void* arr, int32 prevNum);

static __forceinline void InitFStringFromAnsi(FString& s, const char* src, int32 len)
{
    s.Text.Data = nullptr;
    s.Text.Num = len;
    s.Text.Max = 0;
    TArrayWCharResizeGrow(&s.Text, 0);
    Unknown_1402399d0(s.Text.Data, len, src, len, 0x3f);
}

static __forceinline void AppendFString(FString& dst, FString& rhs)
{
    int32 rhsLen = rhs.Text.Num;
    int32 addChars = rhsLen ? rhsLen - 1 : 0;
    int32 dstLen = dst.Text.Num;
    int32 needNull = (!dstLen && addChars) ? 1 : 0;
    int32 newMax = dstLen + addChars + needNull;
    if (newMax > dst.Text.Max)
        Unknown_140246ed0(&dst.Text, newMax);
    if (addChars)
    {
        int64 oldNum = dst.Text.Num;
        int32 newNum = (oldNum == 0 ? 1 : 0) + (int32)oldNum + addChars;
        dst.Text.Num = newNum;
        if (newNum > dst.Text.Max)
            TArrayWCharResizeGrow(&dst.Text, (int32)oldNum);
        int64 writeOff = oldNum - (oldNum != 0 ? 1 : 0);
        int64 bytes = (int64)addChars * 2;
        wchar_t* dest = dst.Text.Data + writeOff;
        FMemoryMove(dest, rhs.Text.Data, bytes);
        *(wchar_t*)((uint8*)dest + bytes) = 0;
    }
}

static __forceinline FString MakeDayName(
    const char* prefix,
    int32 prefixLen,
    int32 day)
{
    FString prefixStr;
    InitFStringFromAnsi(prefixStr, prefix, prefixLen);

    FString numStr;
    numStr.Text.Data = nullptr;
    numStr.Text.Num = 0;
    numStr.Text.Max = 0;
    Unknown_1404b80a0(&numStr, day);

    FString combined;
    if (prefixStr.Text.Num > 1)
    {
        FString tmp;
        tmp.Text.Data = prefixStr.Text.Data;
        tmp.Text.Num = prefixStr.Text.Num;
        tmp.Text.Max = prefixStr.Text.Max;
        prefixStr.Text.Data = nullptr;
        prefixStr.Text.Num = 0;
        prefixStr.Text.Max = 0;
        AppendFString(tmp, numStr);
        combined.Text.Data = tmp.Text.Data;
        combined.Text.Num = tmp.Text.Num;
        combined.Text.Max = tmp.Text.Max;
        tmp.Text.Data = nullptr;
        tmp.Text.Num = 0;
        tmp.Text.Max = 0;
    }
    else
    {
        combined.Text.Data = numStr.Text.Data;
        combined.Text.Num = numStr.Text.Num;
        combined.Text.Max = numStr.Text.Max;
        numStr.Text.Data = nullptr;
        numStr.Text.Num = 0;
        numStr.Text.Max = 0;
    }

    if (numStr.Text.Data)
        FMemoryFree(numStr.Text.Data);
    if (prefixStr.Text.Data)
        FMemoryFree(prefixStr.Text.Data);
    return combined;
}

static __forceinline UDayConditionsLogger_UE* CreateDayLogger(
    AWorldTimeAndConditions* self,
    const FString& nameStr)
{
    FName objName;
    const wchar_t* namePtr = nameStr.Text.Num ? nameStr.Text.Data : L"";
    FNameConstruct(&objName, namePtr, 1);
    void* cls = sub_14049e910();
    UDayConditionsLogger_UE* logger = reinterpret_cast<UDayConditionsLogger_UE*>(
        ConstructSubobject(self, *(uint64*)&objName, cls, cls, true, false, false));
    logger->ClassInit();
    return logger;
}

static __forceinline void PushLogger(TArray<UDayConditionsLogger_UE*>& arr, UDayConditionsLogger_UE* logger)
{
    int32 idx = arr.Num;
    int32 newNum = (int32)idx + 1;
    arr.Num = newNum;
    if (newNum > arr.Max)
        Unknown_1402ff420(&arr, (int32)idx);
    arr.Data[idx] = logger;
}

AWorldTimeAndConditions* AWorldTimeAndConditions_Constructor(AWorldTimeAndConditions* self)
{
    Unknown_141174200(self);
    *reinterpret_cast<uint64**>(self) = &VTable_141fa4ca8;

    self->myTimeProfile.Class = nullptr;
    self->timeProfileInstance = nullptr;
    self->disableWeatherSystem = false;
    self->earlyWSCeremonyHoursLength = 3.0f;
    self->earlyWSCloudsLevel = 0.0f;
    self->earlyWSRainLevel = 0.0f;
    self->earlyWSFogLevel = 0.0f;
    self->weatherProfileInstance = nullptr;
    self->disableSkyCalculations = false;
    self->standardGametimeMultiplier = 12.0f;
    self->standardCloudSpeed = 0.1f;
    self->sunAstralProfile.Class = nullptr;
    self->sunBaseInstance = nullptr;
    self->sunRotator = nullptr;
    self->moonAstralProfile.Class = nullptr;
    self->moonInstance = nullptr;
    self->moonRotator = nullptr;
    self->calculationInterval = 1.0f;
    self->minNonCalcFrames = 10;
    self->innerCalcFrameSkip = 1;
    self->weatherSpectrateMode = false;
    self->currentImpactA = 0.0f;
    self->currentImpactB = 0.0f;
    self->currentSeasonA = 0;
    self->currentSeasonB = 0;
    self->loadStarted = false;
    self->absmin_UltraSKyTime = 0.0f;
    self->sunrise_UltraSkyTime = 600.0f;
    self->noon_UltraSkyTime = 1200.0f;
    self->sunset_UltraSkyTime = 1800.0f;
    self->absmax_UltraSKyTime = 2400.0f;
    self->moonPhaseLength = 27.0f;
    self->moonReportedShadows = false;
    self->sunReportedShadows = false;
    self->earlyNiceWeatherEnabled = true;
    self->earlyWSCeremonyEnd = false;
    self->earlyWSEnabledDay = 0;
    self->earlyWSEnabledHour = 0.0f;
    self->debSaveMinute = 0.0f;
    self->yearDaysLen = 48;
    self->seasonClouds.Data = nullptr;
    self->seasonClouds.Num = 0;
    self->seasonClouds.Max = 0;
    self->seasonRainDetails.Data = nullptr;
    self->seasonRainDetails.Num = 0;
    self->seasonRainDetails.Max = 0;
    self->seasonHeatProfile.Data = nullptr;
    self->seasonHeatProfile.Num = 0;
    self->seasonHeatProfile.Max = 0;
    self->seasonFogLevels.Data = nullptr;
    self->seasonFogLevels.Num = 0;
    self->seasonFogLevels.Max = 0;
    self->debugMode = false;
    self->debHour = 0;
    self->debDay = 0;
    self->debMinute = 0;
    self->debTimeSpeed = 6.0f;
    self->unknown_474 = 0;
    self->unknown_478 = 0;
    self->skippedCalcFrames = 0;
    self->calcPhase = 0;
    self->calcRunning = false;
    self->unknown_48c = 0;
    self->cloudSampleHours.Data = nullptr;
    self->cloudSampleHours.Num = 0;
    self->cloudSampleHours.Max = 0;
    self->cloudSampleLevels.Data = nullptr;
    self->cloudSampleLevels.Num = 0;
    self->cloudSampleLevels.Max = 0;
    self->cloudSampleIndex = 0;
    self->cloudSampleLimit = 1000;
    self->moonPhaseMidpointDistance = 0.0f;
    reinterpret_cast<uint8*>(self)[0x34] |= 2;

    self->shadowCurveValues = reinterpret_cast<float*>(FMemory_Malloc(20, 0));
    self->shadowCurveTimes = reinterpret_cast<float*>(FMemory_Malloc(20, 0));
    self->unknown_508 = -1;
    self->ultraSkyInited = false;
    self->initiationState = false;
    *reinterpret_cast<int32*>(self->unknown_50f + 1) = -1;

    if (!self->RootComponent)
    {
        FName name;
        FNameConstruct(&name, L"MainScene", 1);
        void* cls = Unknown_141881340();
        self->RootComponent = reinterpret_cast<USceneComponent*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"baseAirSettings", 1);
        void* cls = UAirComponent_StaticClass();
        self->myBaseAirProfile = reinterpret_cast<UAirComponent*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"Weather System", 1);
        void* cls = sub_14049e120();
        self->weatherProfileInstance = reinterpret_cast<UCepWeatherComponent*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"Planet Physics Settings", 1);
        void* cls = sub_1404b05b0();
        self->planetPhysicsData = reinterpret_cast<UWorldPhysicsComponent*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"Current Factors", 1);
        void* cls = sub_1404afc20();
        self->currentFactors = reinterpret_cast<UWTACFactorsComponent*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }

    for (int32 d = 0; d < self->yearDaysLen; ++d)
    {
        FString nameClouds = MakeDayName("seasonClouds", 13, d);
        PushLogger(self->seasonClouds, CreateDayLogger(self, nameClouds));
        FString nameFog = MakeDayName("seasonFogLevels", 16, d);
        PushLogger(self->seasonFogLevels, CreateDayLogger(self, nameFog));
        FString nameRain = MakeDayName("seasonRainDetails", 18, d);
        PushLogger(self->seasonRainDetails, CreateDayLogger(self, nameRain));
        FString nameHeat = MakeDayName("seasonHeatProfile", 18, d);
        PushLogger(self->seasonHeatProfile, CreateDayLogger(self, nameHeat));

        if (nameHeat.Text.Data)
            FMemoryFree(nameHeat.Text.Data);
        if (nameRain.Text.Data)
            FMemoryFree(nameRain.Text.Data);
        if (nameFog.Text.Data)
            FMemoryFree(nameFog.Text.Data);
        if (nameClouds.Text.Data)
            FMemoryFree(nameClouds.Text.Data);
    }

    return self;
}
