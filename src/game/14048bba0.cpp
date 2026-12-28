// address: 0x14048bba0
// name: TArrayA8ResizeShrink
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElemA8
{
    uint8 Data[0xa8];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(FElemA8** data, int32 newMax)
{
    if (*data || newMax != 0)
    {
        *data = (FElemA8*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElemA8), 0);
    }
}

void TArrayA8ResizeShrink(TArray<FElemA8>* arr)
{
    int32 max = arr->Max;
    int32 num = arr->Num;
    int32 slack = max - num;
    uint64 slackBytes = (uint64)(int64)slack * sizeof(FElemA8);
    int32 newMax = max;
    if ((slackBytes >= 0x4000 || 3 * num < 2 * max) && ((uint32)slack > 0x40 || num == 0))
    {
        newMax = num;
        if (newMax > 0)
        {
            newMax = (int32)(FMemory_QuantizeSize((uint64)(int64)num * sizeof(FElemA8), 0) / sizeof(FElemA8));
        }
    }
    if (newMax != arr->Max)
    {
        arr->Max = newMax;
        Reallocate(&arr->Data, newMax);
    }
}
