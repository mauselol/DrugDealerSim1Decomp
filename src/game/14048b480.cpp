// address: 0x14048b480
// name: TArray16ResizeTo
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem16
{
    uint8 Data[0x10];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (uint64)(int64)newMax * sizeof(FElem16), 0);
}

void TArray16ResizeTo(TArray<FElem16>* arr, int32 newMax, int32 currentMax)
{
    if (newMax != 0)
    {
        int32 quantized = (int32)(FMemory_QuantizeSize((uint64)(int64)newMax * sizeof(FElem16), 0) / sizeof(FElem16));
        if (newMax > quantized)
            quantized = 0x7fffffff;
        newMax = quantized;
    }
    if (newMax != currentMax)
        Reallocate(*(void**)&arr->Data, newMax);
    arr->Max = newMax;
}
