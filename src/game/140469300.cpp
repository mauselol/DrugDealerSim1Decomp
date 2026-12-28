// address: 0x140469300
// name: Unknown_140469300
// uses: TArrayFStringResizeGrow = 0x140246b70
// uses: BitArrayAdd = 0x1402e1e20
#include "core.h"

struct FFreeSlot16
{
    int32 PrevFreeIndex;
    int32 NextFreeIndex;
    uint8 unknown_8[0x8];
};

static_assert(sizeof(FFreeSlot16) == 16);

using FFreeListStorage = TSparseStorage<FFreeSlot16>;

struct FAllocationInfo
{
    int32 Index;
    FFreeSlot16* Pointer;
};

// Picks a if it is not null, else b, without a branch (Unreal's helper of the same name).
static inline uint32* IfAThenAElseB(uint32* a, uint32* b)
{
    const uint64 intA = reinterpret_cast<uint64>(a);
    const uint64 intB = reinterpret_cast<uint64>(b);
    const uint64 maskB = 0 - (uint64)(!intA);
    return reinterpret_cast<uint32*>(intA | (maskB & intB));
}

static inline uint32* GetWords(FAllocationBits& bits)
{
    return IfAThenAElseB(bits.SecondaryData, bits.InlineData);
}

void TArrayFStringResizeGrow(void* arr, int32 prevNum);
void BitArrayAdd(FAllocationBits* bits, bool value);

static inline int32 AddIndex(FFreeListStorage* self)
{
    if (self->NumFreeIndices)
    {
        int32 index = self->FirstFreeIndex;
        self->FirstFreeIndex = self->Elements.Data[self->FirstFreeIndex].NextFreeIndex;
        if (--self->NumFreeIndices)
            self->Elements.Data[self->FirstFreeIndex].PrevFreeIndex = -1;
        return index;
    }
    int32 index = self->Elements.Num++;
    if (self->Elements.Num > self->Elements.Max)
        TArrayFStringResizeGrow(&self->Elements, index);
    BitArrayAdd(&self->Flags, false);
    return index;
}

FAllocationInfo* Unknown_140469300(FFreeListStorage* self, FAllocationInfo* result)
{
    int32 index = AddIndex(self);
    uint32* words = GetWords(self->Flags);
    result->Index = index;
    words[index / 32] |= 1 << (index & 31);
    result->Pointer = &self->Elements.Data[index];
    return result;
}
