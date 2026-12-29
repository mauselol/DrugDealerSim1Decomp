// address: 0x140467850
// name: FSplineCurves::Assign
// Copy assignment of a spline's curves. The type and field names are Unreal's (FSplineCurves, FInterpCurve),
// matched by layout; the game gives none.
// uses: FInterpCurveVector::Assign = 0x140467770
// uses: TArray80ResizeForCopy = 0x14048b610
// uses: TArray20ResizeForCopy = 0x14048b580
#include "core.h"

struct alignas(16) FQuat
{
    float X, Y, Z, W;
};

// FInterpCurvePoint<FQuat>
struct FElem80
{
    float InVal;
    FQuat OutVal;
    FQuat ArriveTangent;
    FQuat LeaveTangent;
    uint8 InterpMode;
};

// FInterpCurvePoint<float>
struct FElem20
{
    float InVal;
    float OutVal;
    float ArriveTangent;
    float LeaveTangent;
    uint8 InterpMode;
};

void TArray80ResizeForCopy(TArray<FElem80>* arr, int32 newMax, int32 prevMax);
void TArray20ResizeForCopy(TArray<FElem20>* arr, int32 newMax, int32 prevMax);

struct FInterpCurvePointVector;

struct FInterpCurveVector
{
    TArray<FInterpCurvePointVector> Points;
    bool bIsLooped;
    float LoopKeyOffset;

    FInterpCurveVector& Assign(const FInterpCurveVector& other);
};

struct FInterpCurveQuat
{
    TArray<FElem80> Points;
    bool bIsLooped;
    float LoopKeyOffset;
};

struct FInterpCurveFloat
{
    TArray<FElem20> Points;
    bool bIsLooped;
    float LoopKeyOffset;
};

struct FSplineCurves
{
    FInterpCurveVector Position;
    FInterpCurveQuat Rotation;
    FInterpCurveVector Scale;
    FInterpCurveFloat ReparamTable;

    FSplineCurves& Assign(const FSplineCurves& other);
};

static __forceinline void CopyQuat(FQuat& to, const FQuat& from)
{
    to.X = from.X;
    to.Y = from.Y;
    to.Z = from.Z;
    to.W = from.W;
}

static __forceinline void CopyPoint(FElem80& to, const FElem80& from)
{
    to.InVal = from.InVal;
    CopyQuat(to.OutVal, from.OutVal);
    CopyQuat(to.ArriveTangent, from.ArriveTangent);
    CopyQuat(to.LeaveTangent, from.LeaveTangent);
    to.InterpMode = from.InterpMode;
}

static __forceinline void CopyPoint(FElem20& to, const FElem20& from)
{
    to.InVal = from.InVal;
    to.OutVal = from.OutVal;
    to.ArriveTangent = from.ArriveTangent;
    to.LeaveTangent = from.LeaveTangent;
    to.InterpMode = from.InterpMode;
}

static __forceinline void CopyToEmpty(TArray<FElem80>& to, const FElem80* source, int32 num, int32 prevMax)
{
    to.Num = num;
    if (num || prevMax)
    {
        TArray80ResizeForCopy(&to, num, prevMax);
        FElem80* dest = to.Data;
        for (int32 count = num; count; --count)
        {
            CopyPoint(*dest, *source);
            ++dest;
            ++source;
        }
    }
    else
        to.Max = num;
}

static __forceinline void CopyToEmpty(TArray<FElem20>& to, const FElem20* source, int32 num, int32 prevMax)
{
    to.Num = num;
    if (num || prevMax)
    {
        TArray20ResizeForCopy(&to, num, prevMax);
        FElem20* dest = to.Data;
        for (int32 count = num; count; --count)
        {
            CopyPoint(*dest, *source);
            ++dest;
            ++source;
        }
    }
    else
        to.Max = num;
}

static __forceinline void CopyCurve(FInterpCurveQuat& to, const FInterpCurveQuat& from)
{
    if (&to.Points != &from.Points)
        CopyToEmpty(to.Points, from.Points.Data, from.Points.Num, to.Points.Max);
    to.bIsLooped = from.bIsLooped;
    to.LoopKeyOffset = from.LoopKeyOffset;
}

static __forceinline void CopyCurve(FInterpCurveFloat& to, const FInterpCurveFloat& from)
{
    if (&to.Points != &from.Points)
        CopyToEmpty(to.Points, from.Points.Data, from.Points.Num, to.Points.Max);
    to.bIsLooped = from.bIsLooped;
    to.LoopKeyOffset = from.LoopKeyOffset;
}

FSplineCurves& FSplineCurves::Assign(const FSplineCurves& other)
{
    Position.Assign(other.Position);
    CopyCurve(Rotation, other.Rotation);
    Scale.Assign(other.Scale);
    CopyCurve(ReparamTable, other.ReparamTable);
    return *this;
}
