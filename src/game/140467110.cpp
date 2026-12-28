// address: 0x140467110
// name: sub_140467110
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memcpy = 0x141e3e33e
#include "core.h"

void FMemoryFree(void* ptr);
void FMemory_Memcpy(void* to, const void* from, uint64 size);

static inline void MoveArrayData(TArray<void>& to, TArray<void>& from)
{
    if (to.Data)
        FMemoryFree(to.Data);
    to.Data = from.Data;
    from.Data = 0;
}

static inline void MoveArrayCounts(TArray<void>& to, TArray<void>& from)
{
    to.Num = from.Num;
    to.Max = from.Max;
    from.Num = 0;
    from.Max = 0;
}

FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from)
{
    if (&to != &from)
    {
        MoveArrayData(to.Elements, from.Elements);
        MoveArrayCounts(to.Elements, from.Elements);
        FAllocationBits* fromBits = &from.Flags;
        FAllocationBits* toBits = &to.Flags;
        auto clearHeap = [&]() { fromBits->SecondaryData = 0; };
        if (&to.Flags != &from.Flags)
        {
            if (!fromBits->SecondaryData)
                FMemory_Memcpy(toBits->InlineData, fromBits->InlineData, sizeof(toBits->InlineData));
            if (toBits->SecondaryData)
                FMemoryFree(toBits->SecondaryData);
            toBits->SecondaryData = fromBits->SecondaryData;
            clearHeap();
            toBits->NumBits = fromBits->NumBits;
            toBits->MaxBits = fromBits->MaxBits;
            fromBits->NumBits = 0;
            fromBits->MaxBits = 0;
        }
        to.FirstFreeIndex = from.FirstFreeIndex;
        to.NumFreeIndices = from.NumFreeIndices;
        from.NumFreeIndices = 0;
        from.FirstFreeIndex = -1;
    }
    return to;
}
