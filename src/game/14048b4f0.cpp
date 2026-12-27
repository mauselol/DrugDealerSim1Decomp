// address: 0x14048b4f0
// name: TArray12ResizeForCopy
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

struct FElem12
{
    uint8 Data[0x0c];
};

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

void TArray12ResizeForCopy(TArray<FElem12>* arr, int32 newMax, int32 prevMax)
{
    int32 allocatedMax = newMax;
    if (newMax != 0)
    {
        uint64 quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem12), 0);
        int32 numElements = (int32)(quantized / sizeof(FElem12));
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
            arr->Data = (FElem12*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem12), 0);
        }
    }
    arr->Max = allocatedMax;
}
