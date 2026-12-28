// address: 0x140499390
// name: ATrainControllerCode::SpawnTrainSegments
// attempt: 127 of 1524 bytes right, 135 of 323 instructions match
// uses: Unknown_140495460 = 0x140495460
// uses: sub_1404aa280 = 0x1404aa280
// uses: RotatorVector = 0x140557e60
// uses: SetActorLocationAndRotation = 0x1411914a0
// uses: SetActorRotation = 0x141192090
// uses: SplineLocationAtDistance = 0x1412fd140
// uses: SplineQuaternionAtDistance = 0x1412fe670
// uses: SpawnActor = 0x141444250
// uses: InitSpawnParameters = 0x141752890
// uses: acosf = 0x141e3e3fe
#include "types/ATrainControllerCode.h"
#include <intrin.h>
#include "types/ATrainRealSegment.h"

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
// Own constructor, as in Unreal: a plain struct of floats on the stack would get a /GS cookie.
namespace { struct FVectorResult { float X, Y, Z; __forceinline FVectorResult() {} }; }
__m128* Unknown_140495460(__m128*, const FVector&, const FVectorResult&);
UClass* sub_1404aa280();
FVectorResult* RotatorVector(const FRotator*, FVectorResult*);
bool SetActorLocationAndRotation(ATrainRealSegment*, FVectorResult, const __m128&, bool, void*, uint8);
bool SetActorRotation(ATrainRealSegment*, const __m128&, uint8);
FVectorResult* SplineLocationAtDistance(USplineComponent*, FVectorResult*, float, int32);
__m128* SplineQuaternionAtDistance(USplineComponent*, __m128*, float, int32);
void InitSpawnParameters(SpawnParameters*);
FUObjectBase* SpawnActor(void*, UClass*, const FVector*, const FRotator*, const SpawnParameters&);
extern "C" float acosf(float);

static inline UClass* SegmentClass(const TSubclassOf<ATrainRealSegment>& type)
{
    auto base = sub_1404aa280();
    for (auto c = type.Class; c; c = c->Super)
        if (c == base) return type.Class;
    return nullptr;
}

static __forceinline ATrainRealSegment* SpawnSegment(void* world, const TSubclassOf<ATrainRealSegment>& type,
    const FVector& location, const FRotator& rotation, const SpawnParameters& params)
{
    UClass* cls = type.Class && SegmentClass(type) ? SegmentClass(type) : sub_1404aa280();
    auto actor = SpawnActor(world, cls, &location, &rotation, params);
    if (!actor) return nullptr;
    auto& target = sub_1404aa280()->Chain;
    auto& chain = actor->Class->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target ? (ATrainRealSegment*)actor : nullptr;
}

static inline int32 Min(int32 a, int32 b) { return a <= b ? a : b; }

static inline void AddSegmentPowerAndWeight(ATrainControllerCode* controller, ATrainRealSegment* segment)
{
    if (!segment) return;
    if (segment->hasEngine == true)
    {
        if (!segment->backwardDirectionEngine)
            controller->forwardEnginePower += segment->enginePower;
        else
            controller->backwardEnginePower += segment->enginePower;
    }
    controller->totalWeigth += segment->weigth;
}

void ATrainControllerCode::SpawnTrainSegments()
{
    using GetWorld = void* (*)(ATrainControllerCode*);
    void* world = (*(GetWorld**)this)[0x140 / sizeof(void*)](this);
    SpawnParameters params;
    InitSpawnParameters(&params);
    params.Owner = this;
    params.CollisionHandling = 1;
    trainLocation = startLocation;
    trainRotation = startRotation;
    if (!unknown_328)
        unknown_328 = SpawnSegment(world, leaderBPLeader, trainLocation, trainRotation, params);
    FVectorResult axle;
    SplineLocationAtDistance(spline, &axle, unknown_328->axleLength, 1);
    __m128 direction;
    Unknown_140495460(&direction, trainLocation, axle);
    __m128 start;
    SplineQuaternionAtDistance(spline, &start, 0.f, 1);
    float dot = start.m128_f32[0] * direction.m128_f32[0] + start.m128_f32[1] * direction.m128_f32[1] + start.m128_f32[2] * direction.m128_f32[2] + start.m128_f32[3] * direction.m128_f32[3];
    float cosine = 2.f * dot * dot - 1.f;
    initialAngle = acosf(cosine < -1.f ? -1.f : cosine < 1.f ? cosine : 1.f);
    SetActorRotation(unknown_328, direction, 0);
    segmentsInit = Min(innerSegmentsSpawn, 10);
    for (int32 i = 0; i < segmentsInit; ++i)
    {
        if (!segments[i])
            segments[i] = SpawnSegment(world, segmentBPClass, trainLocation, trainRotation, params);
        float distance = 0.f;
        if (segmentsInit > 0)
            for (int32 j = 0; j <= i; ++j)
                distance += segments[j]->modelLength;
        FVectorResult forward;
        auto axis = RotatorVector(&trainRotation, &forward);
        FVectorResult location;
        location.X = trainLocation.X - distance * axis->X;
        location.Y = trainLocation.Y - distance * axis->Y;
        location.Z = trainLocation.Z - distance * axis->Z;
        SetActorLocationAndRotation(segments[i], location, direction, false, nullptr, 0);
    }
    forwardEnginePower = backwardEnginePower = 0.f;
    hasForwardPower = hasBackwardPower = false;
    totalWeigth = 0.f;
    AddSegmentPowerAndWeight(this, unknown_328);
    for (int32 i = 0; i < segmentsInit; ++i)
        AddSegmentPowerAndWeight(this, segments[i]);
    if (forwardEnginePower > 1.f) hasForwardPower = true;
    if (backwardEnginePower > 1.f) hasBackwardPower = true;
    unknown_3d0 = 0.f;
    unknown_3dc = unknown_3e0 = 0.f;
    slopeAngle = unknown_3ec = unknown_3f0 = 0.f;
    IsRunning = true;
    unknown_3f4 = true;
}
