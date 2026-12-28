// address: 0x14048b850
// name: TArray32ResizeGrow
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem32
{
    uint8 Data[0x20];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(FElem32** data, int32 newMax)
{
    if (*data || newMax != 0)
    {
        *data = (FElem32*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElem32), 0);
    }
}

void TArray32ResizeGrow(TArray<FElem32>* arr)
{
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint32)num > (uint32)grow)
    {
        grow = (uint64)num + 3 * (uint64)num / 8 + 16;
    }
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(FElem32), 0) / sizeof(FElem32));
    if (num > newMax)
    {
        newMax = 0x7fffffff;
    }
    arr->Max = newMax;
    Reallocate(&arr->Data, newMax);
}
