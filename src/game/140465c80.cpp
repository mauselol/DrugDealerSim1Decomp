// address: 0x140465c80
// name: DestroyEffectSetElements
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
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

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FSetBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);

static inline void EmptyBits(FSetBits* bits)
{
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
}

void DestroyEffectSetElements(void* elements)
{
    FSparseElements* set = (FSparseElements*)elements;
    set->Num = 0;
    if (set->Max != 0)
        ResizeSetElements(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags);
    if (set->Flags.Secondary)
        FMemoryFree(set->Flags.Secondary);
    if (set->Data)
        FMemoryFree(set->Data);
}
