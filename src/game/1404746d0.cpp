// address: 0x1404746d0
// name: EmptySetElements
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
#include "core.h"

struct FSetBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FSparseElements
{
    void* Data;
    int32 Num;
    int32 Max;
    FSetBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FSetBits* bits, int32 prevMax);

static inline void EmptyBits(FSetBits* bits, int32 expected)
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
    set->Num = 0;
    if (set->Max != expected)
        ResizeSetElements(set, expected);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags, expected);
}
