// address: 0x14048a0a0
// name: Unknown_14048a0a0
// Removes a run of slots from a sparse array with 16-byte elements (TSparseArray::RemoveAtUninitialized).
#include "core.h"
#include <intrin.h>

struct FFreeLink
{
    int32 PrevFreeIndex;
    int32 NextFreeIndex;
    uint8 unknown_8[0x8];
};

struct FBitFlags
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FSparseArray16
{
    FFreeLink* Data;
    int32 Num;
    int32 Max;
    FBitFlags AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

static inline uint32* GetData(FBitFlags& flags)
{
    return (uint32*)((uint64)flags.Secondary | (-(int64)!flags.Secondary & (uint64)flags.Inline));
}

void Unknown_14048a0a0(FSparseArray16* array, int32 index, int32 count)
{
    if (count)
    {
        uint32 mask = _rotl(1, index);
        do
        {
            if (array->NumFreeIndices)
                array->Data[array->FirstFreeIndex].PrevFreeIndex = index;
            FFreeLink& link = array->Data[index];
            link.PrevFreeIndex = -1;
            link.NextFreeIndex = array->NumFreeIndices > 0 ? array->FirstFreeIndex : -1;
            array->FirstFreeIndex = index;
            ++array->NumFreeIndices;
            GetData(array->AllocationFlags)[index / 32] &= ~mask;
            mask = _rotl(mask, 1);
            ++index;
        } while (--count);
    }
}
