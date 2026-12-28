// address: 0x1404746d0
// name: EmptySetElements
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
#include "core.h"

void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

static inline void EmptyBits(FAllocationBits* bits, int32 expected)
{
    bits->NumBits = 0;
    int32 newMax = (expected + 31) / 32 * 32;
    if (bits->MaxBits != newMax)
    {
        bits->MaxBits = newMax;
        ResizeBitArray(bits, 0);
    }
}

void EmptySetElements(FSparseElements* set, int32 expected)
{
    set->Elements.Num = 0;
    if (set->Elements.Max != expected)
        ResizeSetElements(set, expected);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags, expected);
}
