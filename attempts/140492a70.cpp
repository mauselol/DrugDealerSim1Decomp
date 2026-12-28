// address: 0x140492a70
// name: ATrainControllerCode::Unknown_140492a70
// attempt: 150 of 1874 bytes right, 150 of 361 instructions match
// uses: Unknown_1404990e0 = 0x1404990e0
// uses: __imp_rand = 0x141ea38b0
// uses: FrictionCurve = 0x140495d90
// uses: Lerp = 0x140495e80
// uses: GetLocationAtDistanceAlongSpline = 0x1412fd140
// uses: GetRotationAtDistanceAlongSpline = 0x1412ff410
// uses: GetQuaternionAtDistanceAlongSpline = 0x1412fe670
// uses: Unknown_140495460 = 0x140495460
// uses: acosf = 0x141e3e3fe
// uses: SetActorLocationAndRotation = 0x1411914a0
// uses: RotatorVector = 0x140557e60
// uses: ATrainControllerCode::calcSegmentDistanceToLeader = 0x1404955d0
// uses: Unknown_140499390 = 0x140499390
#include "types/ATrainControllerCode.h"
#include "types/ATrainRealSegment.h"

namespace {
struct FQuat
{
    float X, Y, Z, W;
    __forceinline FQuat() {}
    __forceinline FQuat(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}
};
struct Vec3
{
    float X, Y, Z;
    __forceinline Vec3() {}
    __forceinline Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}
};
struct Rot3
{
    float Pitch, Yaw, Roll;
    __forceinline Rot3() {}
};
}

long long* Unknown_1404990e0(long long* result);
extern "C" __declspec(dllimport) int __cdecl rand();
float FrictionCurve(float factor, int32 order);
float Lerp(float from, float to, float amount);
FVector* GetLocationAtDistanceAlongSpline(USplineComponent* spline, Vec3* out, float distance, uint8 coordinateSpace);
FRotator* GetRotationAtDistanceAlongSpline(USplineComponent* spline, Rot3* out, float distance, uint8 coordinateSpace);
FQuat* GetQuaternionAtDistanceAlongSpline(USplineComponent* spline, FQuat* out, float distance, uint8 coordinateSpace);
FQuat Unknown_140495460(const FVector& from, const FVector& to);
extern "C" float __cdecl acosf(float x);
bool SetActorLocationAndRotation(ATrainRealSegment* actor, Vec3 location, const FQuat& rotation, bool bSweep, void* outSweepHitResult, uint8 teleport);
FVector* RotatorVector(const FRotator* rot, Vec3* out);
void Unknown_140499390(ATrainControllerCode* self);

static inline float CalcAngularDistance(const FQuat& a, const FQuat& b)
{
    float dot = a.X * b.X + a.Y * b.Y + a.Z * b.Z + a.W * b.W;
    float c = 2.0f * dot * dot - 1.0f;
    float m = c < -1.0f ? -1.0f : (c < 1.0f ? c : 1.0f);
    return acosf(m);
}

static inline float LerpInline(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from == to) return from;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

void ATrainControllerCode::Unknown_140492a70(float DeltaTime)
{
    long long startTime;
    Unknown_1404990e0(&startTime);

    float dt = MaxDeltaTime < DeltaTime ? MaxDeltaTime : DeltaTime;
    unknown_3d0 += dt;

    if (IsRunning)
    {
        if (unknown_3e0 >= unknown_52a4)
        {
            float maxSec = maxInterval * 60.0f;
            float minSec = minInterval * 60.0f;
            IsRunning = false;
            unknown_3d0 = 0.0f;
            unknown_3e0 = 0.0f;
            unknown_400 = 0.0f;
            unknown_404 = minSec + ((float)rand() * (1.0f / 32767.0f)) * (maxSec - minSec);
        }
        else
        {
            float slopeFactor = 0.0f;
            if (slopeAngle > 0.0f)
            {
                if (slopeAngle >= 1.04719758f)
                    slopeFactor = 1.0f;
                else
                {
                    float norm = slopeAngle * 0.95492965f;
                    if (norm > 0.01f)
                        slopeFactor = FrictionCurve(norm, 3);
                    else
                        slopeFactor = norm;
                }
            }
            float clampedSlope = slopeFactor < 0.9f ? slopeFactor : 0.9f;
            float accelFactor = (forwardEnginePower / totalWeigth) * constPMRmultiplier;
            float speedDiff = MaxSpeed - unknown_3dc;
            float targetSpeed = (1.0f - clampedSlope) * MaxSpeed;
            float deltaSpeed = LerpInline(0.0f, speedDiff, accelFactor);

            if (unknown_3dc > targetSpeed)
            {
                float dtClamped = frictionForcePropagation < dt ? frictionForcePropagation : dt;
                deltaSpeed -= (dtClamped / frictionForcePropagation) * speedDiff;
            }

            float newSpeed = unknown_3dc + deltaSpeed;
            unknown_3dc = newSpeed;
            if (newSpeed < 0.0f)
            {
                newSpeed = 0.1f;
                unknown_3dc = 0.1f;
            }
            unknown_3e0 += newSpeed * dt;

            Vec3 locTmp;
            trainLocation = *GetLocationAtDistanceAlongSpline(spline, &locTmp, unknown_3e0, 1);
            trainRotation = *GetRotationAtDistanceAlongSpline(spline, (Rot3*)&locTmp, unknown_3e0, 1);

            Vec3 frontLoc;
            GetLocationAtDistanceAlongSpline(spline, &frontLoc, unknown_3e0 + unknown_328->axleLength, 1);
            FQuat leaderRot = Unknown_140495460(trainLocation, *(const FVector*)&frontLoc);

            FQuat splineQuat;
            slopeAngle = CalcAngularDistance(leaderRot, *GetQuaternionAtDistanceAlongSpline(spline, &splineQuat, unknown_3e0, 1)) - initialAngle;

            SetActorLocationAndRotation(unknown_328, *(Vec3*)&trainLocation, leaderRot, false, nullptr, 0);

            for (int32 i = 0; i < segmentsInit; ++i)
            {
                ATrainRealSegment* seg = segments[i];
                float dist = unknown_3e0 - calcSegmentDistanceToLeader(i);
                float frontDist = dist + seg->axleLength;
                Vec3 backPos;
                Vec3 frontPos;
                FQuat segRot;
                float segSlope = 0.0f;

                if (dist < 0.0f)
                {
                    Vec3 dir;
                    FVector* d = RotatorVector(&startRotation, &dir);
                    backPos.X = startLocation.X + d->X * dist;
                    backPos.Y = startLocation.Y + d->Y * dist;
                    backPos.Z = startLocation.Z + d->Z * dist;
                    if (frontDist < 0.0f)
                    {
                        Vec3 dir2;
                        FVector* d2 = RotatorVector(&startRotation, &dir2);
                        frontPos.X = startLocation.X + d2->X * frontDist;
                        frontPos.Y = startLocation.Y + d2->Y * frontDist;
                        frontPos.Z = startLocation.Z + d2->Z * frontDist;
                    }
                    else
                    {
                        Vec3 tmp;
                        FVector* p = GetLocationAtDistanceAlongSpline(spline, &tmp, frontDist, 1);
                        frontPos.X = p->X;
                        frontPos.Y = p->Y;
                        frontPos.Z = p->Z;
                    }
                    segRot = Unknown_140495460(*(const FVector*)&backPos, *(const FVector*)&frontPos);
                }
                else
                {
                    Vec3 tmpBack;
                    Vec3 tmpFront;
                    FVector* pb = GetLocationAtDistanceAlongSpline(spline, &tmpBack, dist, 1);
                    backPos.X = pb->X;
                    backPos.Y = pb->Y;
                    backPos.Z = pb->Z;
                    FVector* pf = GetLocationAtDistanceAlongSpline(spline, &tmpFront, dist + seg->axleLength, 1);
                    frontPos.X = pf->X;
                    frontPos.Y = pf->Y;
                    frontPos.Z = pf->Z;
                    segRot = Unknown_140495460(*(const FVector*)&backPos, *(const FVector*)&frontPos);
                    if (dist > 0.0f)
                    {
                        FQuat sq;
                        segSlope = CalcAngularDistance(segRot, *GetQuaternionAtDistanceAlongSpline(spline, &sq, dist, 1)) - initialAngle;
                    }
                }
                seg->lastAngle = segSlope;
                SetActorLocationAndRotation(seg, backPos, segRot, false, nullptr, 0);
            }
        }
    }
    else
    {
        unknown_400 += dt;
        if (unknown_400 >= unknown_404)
            Unknown_140499390(this);
    }

    long long endTime;
    Unknown_1404990e0(&endTime);
    long long elapsed = (int32)(endTime - startTime);
    unknown_5228 = elapsed;
    if (elapsed > unknown_5230)
        unknown_5230 = elapsed;
    unknown_3f8++;
    if (unknown_3f8 % 500 == 0)
        unknown_5230 = 0;
}
