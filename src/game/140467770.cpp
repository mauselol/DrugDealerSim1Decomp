// address: 0x140467770
// name: FInterpCurveVector::Assign
// Copy assignment of a vector curve. The type and field names are Unreal's (FInterpCurve<FVector>),
// matched by layout; the game gives none.
// uses: TArray2CResizeForCopy = 0x14048b6a0
#include "core.h"

// FInterpCurvePoint<FVector>
struct FElem2C
{
    float InVal;
    FVector OutVal;
    FVector ArriveTangent;
    FVector LeaveTangent;
    uint8 InterpMode;
};

void TArray2CResizeForCopy(TArray<FElem2C>* arr, int32 newMax, int32 prevMax);

struct FInterpCurveVector
{
    TArray<FElem2C> Points;
    bool bIsLooped;
    float LoopKeyOffset;

    FInterpCurveVector& Assign(const FInterpCurveVector& other);
};

static __forceinline void CopyPoint(FElem2C& to, const FElem2C& from)
{
    to.InVal = from.InVal;
    to.OutVal = from.OutVal;
    to.ArriveTangent = from.ArriveTangent;
    to.LeaveTangent = from.LeaveTangent;
    to.InterpMode = from.InterpMode;
}

static __forceinline void CopyToEmpty(TArray<FElem2C>& to, const FElem2C* source, int32 num, int32 prevMax)
{
    to.Num = num;
    if (num || prevMax)
    {
        TArray2CResizeForCopy(&to, num, prevMax);
        FElem2C* dest = to.Data;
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

FInterpCurveVector& FInterpCurveVector::Assign(const FInterpCurveVector& other)
{
    if (&Points != &other.Points)
        CopyToEmpty(Points, other.Points.Data, other.Points.Num, Points.Max);
    bIsLooped = other.bIsLooped;
    LoopKeyOffset = other.LoopKeyOffset;
    return *this;
}
