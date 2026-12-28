// address: 0x14048b6a0
// name: TArray2CResizeForCopy
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem2C
{
    uint8 Data[0x2c];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

void TArray2CResizeForCopy(TArray<FElem2C>* arr, int32 newMax, int32 prevMax)
{
    int32 allocatedMax = newMax;
    if (newMax != 0)
    {
        uint64 quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem2C), 0);
        int32 numElements = (int32)(quantized / sizeof(FElem2C));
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
            arr->Data = (FElem2C*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem2C), 0);
        }
    }
    arr->Max = allocatedMax;
}
