// address: 0x140465cf0
// name: Unknown_140465cf0
// uses: ResizeSetElements24 = 0x140246c80
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void ResizeSetElements24(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);

static inline void EmptyBits(FAllocationBits* bits)
{
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
}

void Unknown_140465cf0(FSparseElements* set)
{
    set->Elements.Num = 0;
    if (set->Elements.Max != 0)
        ResizeSetElements24(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags);
    if (set->Flags.SecondaryData)
        FMemoryFree(set->Flags.SecondaryData);
    if (set->Elements.Data)
        FMemoryFree(set->Elements.Data);
}
