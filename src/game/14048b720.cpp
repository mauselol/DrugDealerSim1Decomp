// address: 0x14048b720
// name: TArrayAddictionMarkResizeGrow
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"
#include "types/FAddictionMark.h"

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (uint64)newMax * sizeof(FAddictionMark), 0);
}

void TArrayAddictionMarkResizeGrow(TArray<FAddictionMark>* arr, int32 prevNum)
{
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint32)num > grow)
        grow = (uint64)num + 3 * (uint64)num / 8 + 16;
    uint64 quantized = FMemory_QuantizeSize(grow * sizeof(FAddictionMark), 0);
    int32 newMax = (int32)(quantized / sizeof(FAddictionMark));
    if (num > newMax)
        newMax = 0x7fffffff;
    arr->Max = newMax;
        Reallocate(*(void**)&arr->Data, newMax);
}
