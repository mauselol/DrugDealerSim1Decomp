// address: 0x1402ff420
// name: Unknown_1402ff420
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

// Callers pass the old count too; it is not used here.
void Unknown_1402ff420(void* list, int32 prevNum)
{
    TArray<void*>* arr = (TArray<void*>*)list;
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint64)num > grow)
        grow = num + 3 * (uint64)num / 8 + 16;
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(void*), 0) / sizeof(void*));
    if (num > newMax)
        newMax = 0x7fffffff;
    arr->Max = newMax;
    Reallocate(*(void**)&arr->Data, newMax);
}
