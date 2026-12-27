// address: 0x14048b610
// name: TArray80ResizeForCopy
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem80
{
    uint8 Data[0x50];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

void TArray80ResizeForCopy(TArray<FElem80>* arr, int32 newMax, int32 prevMax)
{
    int32 allocatedMax = newMax;
    if (newMax != 0)
    {
        uint64 quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem80), 0);
        int32 numElements = (int32)(quantized / sizeof(FElem80));
        if (newMax > numElements)
        {
            numElements = 0x7fffffff;
        }
        allocatedMax = numElements;
    }
    if (allocatedMax != prevMax)
    {
        if (arr->Data || allocatedMax != 0)
        {
            arr->Data = (FElem80*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem80), 0);
        }
    }
    arr->Max = allocatedMax;
}
