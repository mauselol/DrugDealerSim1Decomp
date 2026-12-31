// address: 0x14027ef60
// name: Unknown_14027ef60
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(void*& data, int32 newMax)
{
    if (data || newMax != 0)
        data = FMemory_Realloc(data, (uint64)newMax * sizeof(void*), 0);
}

void Unknown_14027ef60(void* list, int32 count)
{
    TArray<void*>* arr = (TArray<void*>*)list;
    if (count != 0)
    {
        int32 newMax = (int32)(FMemory_QuantizeSize((uint64)count * sizeof(void*), 0) / sizeof(void*));
        if (count > newMax)
            newMax = 0x7fffffff;
        count = newMax;
    }
    if (count != arr->Max)
    {
        arr->Max = count;
        Reallocate(*(void**)&arr->Data, count);
    }
}
