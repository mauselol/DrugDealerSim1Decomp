// address: 0x14048ba90
// name: TArrayRaidLogResizeGrow
// uses: FMemory_QuantizeSize = 0x1404f85f0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "types/ATS_Manager.h"

uint64 FMemory_QuantizeSize(uint64 size, uint32 alignment);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline void Reallocate(FTS_RaidLog** data, int32 newMax)
{
    if (*data || newMax != 0)
    {
        *data = (FTS_RaidLog*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FTS_RaidLog), 0);
    }
}

void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum)
{
    int32 num = arr->Num;
    uint64 grow = 4;
    if (arr->Max != 0 || (uint32)num > (uint32)grow)
    {
        grow = (uint64)num + 3 * (uint64)num / 8 + 16;
    }
    int32 newMax = (int32)(FMemory_QuantizeSize(grow * sizeof(FTS_RaidLog), 0) / sizeof(FTS_RaidLog));
    if (num > newMax)
    {
        newMax = 0x7fffffff;
    }
    arr->Max = newMax;
    Reallocate(&arr->Data, newMax);
}
