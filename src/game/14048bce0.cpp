// address: 0x14048bce0
// name: TArrayAddictionMarkResizeTo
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

void TArrayAddictionMarkResizeTo(TArray<FAddictionMark>* arr, int32 newMax)
{
    if (newMax != 0)
    {
        uint64 quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FAddictionMark), 0);
        int32 numElements = (int32)(quantized / sizeof(FAddictionMark));
        if (newMax > numElements)
        {
            numElements = 0x7fffffff;
        }
        newMax = numElements;
    }
    if (newMax != arr->Max)
    {
        arr->Max = newMax;
        Reallocate(*(void**)&arr->Data, newMax);
    }
}
