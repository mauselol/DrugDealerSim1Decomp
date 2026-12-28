// address: 0x14048ba00
// name: TArray40ResizeGrow
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem40
{
    uint8 Data[0x28];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (uint64)newMax * sizeof(FElem40), 0);
}

void TArray40ResizeGrow(TArray<FElem40>* arr)
{
    uint64 grow = 4;
    uint64 num = (int64)arr->Num;
    if (arr->Max != 0 || (uint32)num > (uint32)grow)
        grow = num + 3 * num / 8 + 16;
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(FElem40), 0) / sizeof(FElem40));
    if ((int32)num > newMax)
        newMax = 0x7fffffff;
    arr->Max = newMax;
    Reallocate(*(void**)&arr->Data, newMax);
}
