// address: 0x14048b7c0
// name: TArray24ResizeGrow
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem24
{
    uint8 Data[0x18];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(FElem24** data, int32 newMax)
{
    if (*data || newMax != 0)
    {
        *data = (FElem24*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElem24), 0);
    }
}

void TArray24ResizeGrow(TArray<FElem24>* arr)
{
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint32)num > (uint32)grow)
    {
        grow = (uint64)num + 3 * (uint64)num / 8 + 16;
    }
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(FElem24), 0) / sizeof(FElem24));
    if (num > newMax)
    {
        newMax = 0x7fffffff;
    }
    arr->Max = newMax;
    Reallocate(&arr->Data, newMax);
}
