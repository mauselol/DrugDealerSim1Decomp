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
    uint8 InlineBits[0x10];                                     // 0x10
    uint32* SecondaryBits;                                      // 0x20
    int32 NumBits;                                              // 0x28
    int32 MaxBits;                                              // 0x2c
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

void FSparseElementsResize(void* elements, int32 newMax);
void ResizeBitArray(void* bits, int32 newMax);
void FMemoryFree(void* ptr);

static inline void EmptyBits(uint8* bits)
{
    *(int32*)(bits + 0x18) = 0;
    if (*(int32*)(bits + 0x1c) != 0)
    {
        *(int32*)(bits + 0x1c) = 0;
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
    EmptyBits(self->InlineBits);
    if (self->SecondaryBits)
        FMemoryFree(self->SecondaryBits);
    if (self->Data)
        FMemoryFree(self->Data);
}
