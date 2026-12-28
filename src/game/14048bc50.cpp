// address: 0x14048bc50
// name: TArray16ResizeShrink
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem16
{
    uint8 Data[0x10];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline int32 SlackShrink(int32 num, int32 max)
{
    int32 result;
    const int32 slack = max - num;
    if (((uint64)((int64)slack * 16) >= 16384 || 3 * num < 2 * max) && ((uint32)slack > 64 || num == 0))
    {
        result = num;
        if (result > 0)
            result = (int32)(FMemory_QuantizeSize((uint64)num * sizeof(FElem16), 0) / sizeof(FElem16));
    }
    else
    {
        result = max;
    }
    return result;
}

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (int64)newMax * sizeof(FElem16), 0);
}

void TArray16ResizeShrink(TArray<FElem16>* arr)
{
    const int32 newMax = SlackShrink(arr->Num, arr->Max);
    if (newMax != arr->Max)
    {
        arr->Max = newMax;
        Reallocate(*(void**)&arr->Data, newMax);
    }
}
