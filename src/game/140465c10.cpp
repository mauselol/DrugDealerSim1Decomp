// address: 0x140465c10
// name: DestroySetElements
// uses: FSparseElementsResize = 0x14027f2c0
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

struct FSetElements
{
    uint8* Data;                                                // 0x0
    int32 Num;                                                  // 0x8
    int32 Max;                                                  // 0xc
    FAllocationBits Flags;
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

void FSparseElementsResize(void* elements, int32 newMax);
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

void DestroySetElements(FSetElements* self)
{
    self->Num = 0;
    if (self->Max != 0)
        FSparseElementsResize(self, 0);
    self->FirstFreeIndex = -1;
    self->NumFreeIndices = 0;
    EmptyBits(&self->Flags);
    if (self->Flags.SecondaryData)
        FMemoryFree(self->Flags.SecondaryData);
    if (self->Data)
        FMemoryFree(self->Data);
}
