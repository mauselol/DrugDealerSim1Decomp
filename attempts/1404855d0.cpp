// address: 0x1404855d0
// name: AWorldTimeAndConditions::PureInit
// attempt: 147 of 1614 bytes right, 144 of 348 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: UCepWeatherComponent::init = 0x140496ec0
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
// uses: sub_14049aa30 = 0x14049aa30
// uses: sub_1404a7190 = 0x1404a7190
// uses: sub_1404b15e0 = 0x1404b15e0
// uses: FMemory_Malloc = 0x1404f6660
// uses: QuatRotator = 0x1405533d0
// uses: SpawnActor = 0x141444250
// uses: InitSpawnParameters = 0x141752890
// uses: ZeroVector = 0x142ddaac0
// uses: ZeroRotator = 0x142ddaad0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"
#include <intrin.h>

struct FClassBaseChain { FClassBaseChain** Bases; int32 Depth; };
class UClass
{
    public:
    uint8 unknown_000[0x30];
    UClass* Super;
    uint8 unknown_038[0x50];
    FClassBaseChain Chain;
};
struct FUObjectBase { void* VTable; int32 Flags, Index; UClass* Class; FName Name; };
struct SpawnParameters
{
    FName Name;
    void *Template, *Owner, *Instigator, *OverrideLevel;
    uint8 CollisionHandling;
    uint16 Flags;
    uint32 ObjectFlags;
};
// Own constructors, as in Unreal: a plain struct of floats on the stack would get a /GS cookie.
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
class USceneComponent
{
    public:
    uint8 unknown_000[0x180];
    float Rotation[4], Translation[4];
    uint8 unknown_1a0[0x20];
    float CachedRotation[4];
    FRotatorValue CachedRotator;
};
extern FVector ZeroVector;
extern FRotator ZeroRotator;
void TArrayFloatResizeGrow(void*, int32);
void* FMemory_Malloc(uint64, uint32);
UClass* sub_14049aa30();
UClass* sub_1404a7190();
void sub_1404b15e0(AWorldTimeAndConditions*);
FRotatorValue* QuatRotator(const __m128*, FRotatorValue*);
void InitSpawnParameters(SpawnParameters*);
FUObjectBase* SpawnActor(void*, UClass*, const FVector*, const FRotator*, const SpawnParameters&);

static inline auto samplesResult(TArray<float>& samples)
{
    return samples.Num > samples.Max;
}

static __forceinline void Append(TArray<float>& samples, float value)
{
    size_t index = samples.Num++;
    if (samplesResult(samples)) TArrayFloatResizeGrow(&samples, index);
    samples.Data[index] = value;
}

template<class T>
static __forceinline UClass* ProfileClass(const TSubclassOf<T>& type, UClass* base)
{
    {
        auto c = type.Class;
        if (c)
        {
            do
            {
                if (c == base) return type.Class;
                c = c->Super;
            } while (c);
        }
    }
    return nullptr;
}

template<class T>
static __forceinline T* SpawnProfile(void* world, UClass* cls, const FVector& location, const FRotator& rotation,
const SpawnParameters& params, UClass* (*base)())
{
    auto actor = SpawnActor(world, cls, &location, &rotation, params);
    if (!actor) return nullptr;
    auto& target = base()->Chain;
    auto& chain = actor->Class->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target ? (T*)actor : nullptr;
}

static inline FVectorValue Location(USceneComponent* root)
{
    if (!root) return reinterpret_cast<const FVectorValue&>(ZeroVector);
    auto v = _mm_loadu_ps(root->Translation);
    FVectorValue result;
    _mm_store_ss(&result.X, v);
    _mm_store_ss(&result.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&result.Z, _mm_shuffle_ps(v, v, 0xaa));
    return result;
}

static inline FRotatorValue Rotation(USceneComponent* root)
{
    if (!root) return reinterpret_cast<const FRotatorValue&>(ZeroRotator);
    auto q = _mm_loadu_ps(root->Rotation);
    if (_mm_movemask_ps(_mm_cmpneq_ps(_mm_loadu_ps(root->CachedRotation), q)))
    {
        _mm_storeu_ps(root->CachedRotation, q);
        FRotatorValue result;
        root->CachedRotator = *QuatRotator(&q, &result);
    }
    return root->CachedRotator;
}

void AWorldTimeAndConditions::PureInit()
{
    {
        int32 i = 0;
        if (i < cloudSampleLimit)
        {
            do
            {
                ++i;
                Append(cloudSampleHours, 0.f);
                Append(cloudSampleLevels, -1.f);
            } while (i < cloudSampleLimit);
        }
    }
    shadowCurveValues = (float*)FMemory_Malloc(5 * sizeof(float), 0);
    shadowCurveTimes = (float*)FMemory_Malloc(5 * sizeof(float), 0);
    shadowCurveValues[0] = absmin_UltraSKyTime;
    shadowCurveValues[1] = sunrise_UltraSkyTime;
    shadowCurveValues[2] = noon_UltraSkyTime;
    shadowCurveValues[3] = sunset_UltraSkyTime;
    shadowCurveValues[4] = absmax_UltraSKyTime;
    shadowCurveTimes[0] = 0.f;
    shadowCurveTimes[1] = 6.f;
    shadowCurveTimes[2] = 12.f;
    shadowCurveTimes[3] = 18.f;
    shadowCurveTimes[4] = 24.f;
    unknown_508 = -1;
    using GetWorld = void* (*)(AWorldTimeAndConditions*);
    void* world = (*(GetWorld**)this)[0x140 / sizeof(void*)](this);
    SpawnParameters params;
    InitSpawnParameters(&params);
    params.Owner = this;
    params.CollisionHandling = 1;
    actorLocation = Location(RootComponent);
    actorRotation = Rotation(RootComponent);
    if (debugMode)
    {
        timeProfileInstance = SpawnProfile<ATimeProfile>(world, sub_1404a7190(), actorLocation, actorRotation, params, sub_1404a7190);
        timeProfileInstance->iTimeMultiplier = debTimeSpeed;

        timeProfileInstance->iHour = debHour;
        timeProfileInstance->iDay = debDay;
        timeProfileInstance->iMinute = debMinute;

        ultraSkyInited = false;
        timeProfileInstance->iSec = 0.f;
        timeProfileInstance->NormalizeTime();
    }
    else if (!timeProfileInstance)
    {
        auto cls = myTimeProfile.Class && ProfileClass(myTimeProfile, sub_1404a7190())
        ? ProfileClass(myTimeProfile, sub_1404a7190()) : sub_1404a7190();
        timeProfileInstance = SpawnProfile<ATimeProfile>(world, cls, actorLocation, actorRotation, params, sub_1404a7190);
    }
    timeProfileInstance->instanceTime = 0.f;
    if (!sunBaseInstance)
    {
        auto cls = sunAstralProfile.Class && ProfileClass(sunAstralProfile, sub_14049aa30())
        ? ProfileClass(sunAstralProfile, sub_14049aa30()) : sub_14049aa30();
        sunBaseInstance = SpawnProfile<AAstralProfile>(world, cls, actorLocation, actorRotation, params, sub_14049aa30);
    }
    if (!moonInstance)
    {
        if (moonAstralProfile.Class && ProfileClass(moonAstralProfile, sub_14049aa30()))
        {
            moonInstance = SpawnProfile<AAstralProfile>(world, (ProfileClass(moonAstralProfile, sub_14049aa30())), actorLocation, actorRotation, params, sub_14049aa30);
        }
    }
    if (!disableWeatherSystem)
    {
        if (!weatherProfileInstance->currentTimeInstance)
            weatherProfileInstance->currentTimeInstance = timeProfileInstance;
        weatherProfileInstance->rootHandler = this;
        weatherProfileInstance->init();
    }
    calcPhase = 0;
    unknown_474 = 0;
    initiationState = true;
    sub_1404b15e0(this);
}
