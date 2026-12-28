// address: 0x14048a160
// name: Unknown_14048a160
// Removes slots from a sparse array of 0x18-byte elements without destroying them.
#include "core.h"

struct FFreeSlot
{
    int32 PrevFreeIndex;
    int32 NextFreeIndex;
    uint8 unused[0x10];
};

struct FBitReference
{
    uint32& Word;
    uint32 Mask;
};

struct FInlineBits
{
    uint32 Inline[4];
    uint32* Secondary;
};

static inline uint32* GetBits(FInlineBits& bits)
{
    // Unreal's IfAThenAElseB: the secondary block if there is one, else the inline words.
    uint64 secondary = (uint64)bits.Secondary;
    return (uint32*)(secondary | ((uint64)bits.Inline & (0 - (uint64)!secondary)));
}

static inline void ClearBit(const FBitReference& bit)
{
    bit.Word &= ~bit.Mask;
}

struct FSparseSlots
{
    FFreeSlot* Data;
    int32 Num;
    int32 Max;
    FInlineBits Flags;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

void Unknown_14048a160(FSparseSlots* array, int32 index, int32 count)
{
    for (; count; --count)
    {
        if (array->NumFreeIndices)
            array->Data[array->FirstFreeIndex].PrevFreeIndex = index;
        FFreeSlot& slot = array->Data[index];
        slot.PrevFreeIndex = -1;
        slot.NextFreeIndex = array->NumFreeIndices > 0 ? array->FirstFreeIndex : -1;
        array->FirstFreeIndex = index;
        ++array->NumFreeIndices;
        FBitReference bit = { GetBits(array->Flags)[index / 32], 1u << (index & 31) };
        ClearBit(bit);
        ++index;
    }
}
