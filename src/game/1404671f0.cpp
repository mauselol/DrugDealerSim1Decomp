// address: 0x1404671f0
// name: Unknown_1404671f0
// uses: FindFirstSetBit = 0x14023f060
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memcpy = 0x141e3e33e
#include "core.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

void FindFirstSetBit(FSetBitIterator* it);
void FMemoryFree(void* ptr);
void FMemory_Memcpy(void* to, const void* from, uint64 size);

// The move assignment of a sparse array whose 32 byte elements own one string; the rest of the element is unknown.
struct FElementWithStringAt8
{
    uint8 unknown_00[0x8];
    FString String;                                             // 0x8
    uint8 unknown_18[0x8];
};

typedef TSparseStorage<FElementWithStringAt8> FStringAt8Array;

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = BitWords(flags);
    int32 num = flags.NumBits;
    int32 lastWord = (num - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = num;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

namespace {
struct FElementIterator
{
    FStringAt8Array* Array;
    FSetBitIterator Bits;
    __forceinline FElementIterator(FStringAt8Array* array, const FSetBitIterator& bits) : Array(array), Bits(bits) {}
};
}

static __forceinline FElementIterator MakeIterator(FStringAt8Array* array, int32 start)
{
    return FElementIterator(array, MakeBitIterator(array->Flags, start));
}

static __forceinline bool NotEqual(const FElementIterator& a, const FElementIterator& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Array == b.Array);
}

static __forceinline void DestructElements(FStringAt8Array* array)
{
    FElementIterator it = MakeIterator(array, 0);
    FElementIterator end = MakeIterator(array, array->Flags.NumBits);
    for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
    {
        FElementWithStringAt8& element = it.Array->Elements.Data[it.Bits.CurrentBitIndex];
        if (element.String.Text.Data)
            FMemoryFree(element.String.Text.Data);
    }
}

// Frees what 'to' owns and takes over the allocation of 'from'.
template <typename T>
static __forceinline void MoveAllocation(T*& to, T*& from)
{
    if (to)
        FMemoryFree(to);
    to = from;
    from = nullptr;
}

static __forceinline void MoveArray(TArray<FElementWithStringAt8>& to, TArray<FElementWithStringAt8>& from)
{
    MoveAllocation(to.Data, from.Data);
    to.Num = from.Num;
    to.Max = from.Max;
    from.Num = 0;
    from.Max = 0;
}

static __forceinline void MoveBits(FAllocationBits* to, FAllocationBits* from)
{
    if (to != from)
    {
        if (!from->SecondaryData)
            FMemory_Memcpy(to->InlineData, from->InlineData, sizeof(to->InlineData));
        MoveAllocation(to->SecondaryData, from->SecondaryData);
        to->NumBits = from->NumBits;
        to->MaxBits = from->MaxBits;
        from->NumBits = 0;
        from->MaxBits = 0;
    }
}

FStringAt8Array& Unknown_1404671f0(FStringAt8Array& to, FStringAt8Array& from)
{
    if (&to != &from)
    {
        DestructElements(&to);
        MoveArray(to.Elements, from.Elements);
        MoveBits(&to.Flags, &from.Flags);
        to.FirstFreeIndex = from.FirstFreeIndex;
        to.NumFreeIndices = from.NumFreeIndices;
        from.NumFreeIndices = 0;
        from.FirstFreeIndex = -1;
    }
    return to;
}
