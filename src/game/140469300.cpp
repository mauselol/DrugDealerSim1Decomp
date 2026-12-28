// address: 0x140469300
// name: Unknown_140469300
// uses: TArrayFStringResizeGrow = 0x140246b70
// uses: BitArrayAdd = 0x1402e1e20
#include "core.h"

struct FSetBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FElement
{
    int32 PrevFreeIndex;
    int32 NextFreeIndex;
    uint8 unknown_8[0x8];
};

struct FSparseElements
{
    TArray<FElement> Data;
    FSetBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

struct FAllocationInfo
{
    int32 Index;
    FElement* Pointer;
};

// Unreal picks the heap pointer if there is one, else the inline words.
struct FBitAllocator
{
    uint32 Inline[4];
    uint32* Secondary;
};

// Picks a if it is not null, else b, without a branch (Unreal's helper of the same name).
static inline uint32* IfAThenAElseB(uint32* a, uint32* b)
{
    const uint64 intA = reinterpret_cast<uint64>(a);
    const uint64 intB = reinterpret_cast<uint64>(b);
    const uint64 maskB = 0 - (uint64)(!intA);
    return reinterpret_cast<uint32*>(intA | (maskB & intB));
}

static inline uint32* GetWords(const FBitAllocator& bits)
{
    return IfAThenAElseB(bits.Secondary, (uint32*)bits.Inline);
}

void TArrayFStringResizeGrow(TArray<FElement>* list, int32 prevNum);
void BitArrayAdd(FSetBits* bits, bool value);

static inline int32 AddIndex(FSparseElements* self)
{
    if (self->NumFreeIndices)
    {
        int32 index = self->FirstFreeIndex;
        self->FirstFreeIndex = self->Data.Data[self->FirstFreeIndex].NextFreeIndex;
        if (--self->NumFreeIndices)
            self->Data.Data[self->FirstFreeIndex].PrevFreeIndex = -1;
        return index;
    }
    int32 index = self->Data.Num++;
    if (self->Data.Num > self->Data.Max)
        TArrayFStringResizeGrow(&self->Data, index);
    BitArrayAdd(&self->Flags, false);
    return index;
}

FAllocationInfo* Unknown_140469300(FSparseElements* self, FAllocationInfo* result)
{
    int32 index = AddIndex(self);
    uint32* words = GetWords(*reinterpret_cast<FBitAllocator*>(&self->Flags));
    result->Index = index;
    words[index / 32] |= 1 << (index & 31);
    result->Pointer = &self->Data.Data[index];
    return result;
}
