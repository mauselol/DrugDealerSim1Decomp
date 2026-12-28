// address: 0x140466780
// name: Unknown_140466780
// uses: TArray136ResizeForCopy = 0x14048b3f0
// uses: FMemoryMove = 0x141e3e34a
#include "core.h"

// TArray copy assignment for 0x88-byte elements.
struct FElem136
{
    uint8 Data[0x88];
};

void TArray136ResizeForCopy(TArray<FElem136>* arr, int32 newMax, int32 prevMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);

TArray<FElem136>* Unknown_140466780(TArray<FElem136>* dst, const TArray<FElem136>* src)
{
    if (dst != src)
    {
        int32 prevMax = dst->Max;
        FElem136* data = src->Data;
        int32 num = src->Num;
        dst->Num = num;
        if (num || prevMax)
        {
            TArray136ResizeForCopy(dst, num, prevMax);
            FMemoryMove(dst->Data, data, (uint64)num * sizeof(FElem136));
        }
        else
        {
            dst->Max = num;
        }
    }
    return dst;
}
