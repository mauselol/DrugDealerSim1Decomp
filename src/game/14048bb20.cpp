// address: 0x14048bb20
// name: Unknown_14048bb20
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem16
{
    uint8 Data[0x10];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline int32 CalculateSlackGrow(int32 num, int32 max)
{
    uint64 grow = 4;
    if (max != 0 || (uint32)num > (uint32)grow)
        grow = (uint64)num + 3 * (uint64)num / 8 + 16;
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(FElem16), 0) / sizeof(FElem16));
    if (num > newMax)
        newMax = 0x7fffffff;
    return newMax;
}

static inline void ResizeAllocation(FElem16*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = (FElem16*)FMemory_Realloc(data, (uint64)newMax * sizeof(FElem16), 0);
}

void Unknown_14048bb20(TArray<FElem16>* arr)
{
    ResizeAllocation(arr->Data, arr->Max = CalculateSlackGrow(arr->Num, arr->Max));
}
