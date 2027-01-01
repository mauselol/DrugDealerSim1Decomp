// address: 0x1404855d0
// name: AWorldTimeAndConditions::PureInit
// attempt: 963 of 1614 bytes right, 292 of 348 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: ZeroVector = 0x142ddaac0
// uses: ZeroRotator = 0x142ddaad0
// uses: sub_1404a7190 = 0x1404a7190
// uses: sub_14049aa30 = 0x14049aa30
// uses: sub_1404b15e0 = 0x1404b15e0
// uses: FMemory_Malloc = 0x1404f6660
// uses: QuatRotator = 0x1405533d0
// uses: SpawnActor = 0x141444250
// uses: ??0FActorSpawnParameters@@QEAA@XZ = 0x141752890
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
// uses: UCepWeatherComponent::init = 0x140496ec0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/AAstralProfile.h"
#include "types/UCepWeatherComponent.h"
#include <intrin.h>

struct FClassBaseChain
{
    FClassBaseChain** ClassBaseChainArray;
    int32 NumClassBasesInChainMinusOne;
};

class UClass
{
public:
    uint8 unknown_000[0x30];
    UClass* SuperStruct;                                        // 0x030
};

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 InternalIndex;
    uint8* ClassPrivate;
    FName NamePrivate;
};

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

// As in Unreal: a plain struct of floats on the stack would get a /GS cookie.
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
};

struct FRotatorValue
{
    float Pitch, Yaw, Roll;
    __forceinline FRotatorValue() {}
    __forceinline operator const FRotator&() const { return reinterpret_cast<const FRotator&>(*this); }
};
}

struct FQuatRotationCache
{
    float Rotation[4];                                          // 0x00
    FRotatorValue Rotator;                                      // 0x10
};

class USceneComponent
{
public:
    uint8 unknown_000[0x180];
    float Rotation[4];                                          // 0x180
    float Translation[4];                                       // 0x190
    uint8 unknown_1a0[0x20];
    FQuatRotationCache CachedRotationCache;                     // 0x1c0
};

extern FVector ZeroVector;
extern FRotator ZeroRotator;
void TArrayFloatResizeGrow(void* arr, int32 prevNum);
void* FMemory_Malloc(uint64 size, uint32 alignment);
UClass* sub_1404a7190();
UClass* sub_14049aa30();
void sub_1404b15e0(AWorldTimeAndConditions* self);
FRotatorValue* QuatRotator(const __m128* q, FRotatorValue* result);
FUObjectBase* SpawnActor(void* world, UClass* type, const FVector* location, const FRotator* rotation,
                         const FActorSpawnParameters& params);

static inline void AddFloat(TArray<float>* arr, float value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayFloatResizeGrow(arr, index);
    }
    arr->Data[index] = value;
}

static __forceinline FVectorValue GetComponentLocation(const USceneComponent* component)
{
    __m128 v = _mm_loadu_ps(&component->Translation[0]);
    FVectorValue location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

static __forceinline FRotatorValue GetComponentRotation(USceneComponent* component)
{
    __m128 q = _mm_loadu_ps(&component->Rotation[0]);
    FQuatRotationCache* cache = &component->CachedRotationCache;
    if (_mm_movemask_ps(_mm_cmpneq_ps(_mm_loadu_ps(&cache->Rotation[0]), q)))
    {
        _mm_storeu_ps(&cache->Rotation[0], q);
        FRotatorValue result;
        cache->Rotator = *QuatRotator(&q, &result);
    }
    return cache->Rotator;
}

static __forceinline bool IsChildClass(const UClass* current, UClass* base)
{
    for (; current; current = current->SuperStruct)
    {
        if (current == base)
        {
            return true;
        }
    }
    return false;
}

template <class T>
static __forceinline UClass* ProfileClass(const TSubclassOf<T>& type, UClass* base)
{
    if (type.Class && IsChildClass(type.Class, base))
    {
        return type.Class;
    }
    return nullptr;
}

static inline bool IsChildOf(const FUObjectBase* obj, const UClass* targetClass)
{
    const FClassBaseChain* targetChain = (const FClassBaseChain*)((const uint8*)targetClass + 0x88);
    const FClassBaseChain* objChain = (const FClassBaseChain*)(obj->ClassPrivate + 0x88);
    int32 numBases = targetChain->NumClassBasesInChainMinusOne;
    return numBases <= objChain->NumClassBasesInChainMinusOne && objChain->ClassBaseChainArray[numBases] == targetChain;
}

template <class T>
static __forceinline T* SpawnProfile(void* world, UClass* cls, const FVector& location, const FRotator& rotation,
                                     const FActorSpawnParameters& params, UClass* (*base)())
{
    FUObjectBase* actor = SpawnActor(world, cls, &location, &rotation, params);
    if (actor != nullptr)
    {
        if (IsChildOf(actor, base()))
        {
            return (T*)actor;
        }
    }
    return nullptr;
}

void AWorldTimeAndConditions::PureInit()
{
    for (int32 i = 0; i < cloudSampleLimit; i++)
    {
        AddFloat(&cloudSampleHours, 0.0f);
        AddFloat(&cloudSampleLevels, -1.0f);
    }

    shadowCurveValues = (float*)FMemory_Malloc(5 * sizeof(float), 0);
    shadowCurveTimes = (float*)FMemory_Malloc(5 * sizeof(float), 0);
    shadowCurveValues[0] = absmin_UltraSKyTime;
    shadowCurveValues[1] = sunrise_UltraSkyTime;
    shadowCurveValues[2] = noon_UltraSkyTime;
    shadowCurveValues[3] = sunset_UltraSkyTime;
    shadowCurveValues[4] = absmax_UltraSKyTime;
    shadowCurveTimes[0] = 0.0f;
    shadowCurveTimes[1] = 6.0f;
    shadowCurveTimes[2] = 12.0f;
    shadowCurveTimes[3] = 18.0f;
    shadowCurveTimes[4] = 24.0f;
    unknown_508 = -1;

    using GetWorldFunction = void* (*)(AWorldTimeAndConditions*);
    void* world = (*(GetWorldFunction**)this)[0x140 / sizeof(void*)](this);

    FActorSpawnParameters params;
    USceneComponent* root = RootComponent;
    params.Owner = this;
    params.SpawnCollisionHandlingOverride = 1;

    FVectorValue location = root != nullptr
                                ? GetComponentLocation(root)
                                : reinterpret_cast<const FVectorValue&>(ZeroVector);
    actorLocation = location;
    FRotatorValue rotation = root != nullptr
                                 ? GetComponentRotation(root)
                                 : reinterpret_cast<const FRotatorValue&>(ZeroRotator);
    actorRotation = rotation;

    if (debugMode == true)
    {
        timeProfileInstance = SpawnProfile<ATimeProfile>(world, sub_1404a7190(), actorLocation, actorRotation, params, sub_1404a7190);
        float speed = debTimeSpeed;
        timeProfileInstance->iTimeMultiplier = speed;
        ATimeProfile* profile = timeProfileInstance;
        int32 minute = debMinute;
        int32 hour = debHour;
        int32 day = debDay;
        ultraSkyInited = false;
        profile->iDay = day;
        profile->iHour = hour;
        profile->iMinute = minute;
        profile->iSec = 0.0f;
        profile->NormalizeTime();
    }
    else if (!timeProfileInstance)
    {
        auto cls = myTimeProfile.Class && ProfileClass(myTimeProfile, sub_1404a7190())
                       ? ProfileClass(myTimeProfile, sub_1404a7190())
                       : sub_1404a7190();
        timeProfileInstance = SpawnProfile<ATimeProfile>(world, cls, actorLocation, actorRotation, params, sub_1404a7190);
    }

    timeProfileInstance->instanceTime = 0.0f;

    if (!sunBaseInstance)
    {
        if (sunAstralProfile.Class && ProfileClass(sunAstralProfile, sub_14049aa30()))
        {
            sunBaseInstance = SpawnProfile<AAstralProfile>(world, ProfileClass(sunAstralProfile, sub_14049aa30()),
                actorLocation, actorRotation, params, sub_14049aa30);
        }
        else
        {
            sunBaseInstance = SpawnProfile<AAstralProfile>(world, sub_14049aa30(),
                actorLocation, actorRotation, params, sub_14049aa30);
        }
    }

    if (!moonInstance)
    {
        if (moonAstralProfile.Class && ProfileClass(moonAstralProfile, sub_14049aa30()))
        {
            auto cls = ProfileClass(moonAstralProfile, sub_14049aa30());
            moonInstance = SpawnProfile<AAstralProfile>(world, cls, actorLocation, actorRotation, params, sub_14049aa30);
        }
    }

    if (!disableWeatherSystem)
    {
        if (!weatherProfileInstance->currentTimeInstance)
        {
            weatherProfileInstance->currentTimeInstance = timeProfileInstance;
        }
        weatherProfileInstance->rootHandler = this;
        weatherProfileInstance->init();
    }

    calcPhase = 0;
    unknown_474 = 0;
    initiationState = true;
    sub_1404b15e0(this);
}
