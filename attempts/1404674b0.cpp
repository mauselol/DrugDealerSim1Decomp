// address: 0x1404674b0
// name: Unknown_1404674b0
// attempt: 112 of 702 bytes right, 61 of 202 instructions match
// Move assignment of a sparse array of 32 byte elements that start with a string.
// uses: FindFirstSetBit = 0x14023f060
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memcpy = 0x141e3e33e
#include "core.h"
#include <intrin.h>

void* FMemory_Memcpy(void* dest, const void* src, uint64 size);

struct FBitArray
{
    uint32 InlineData[4];
    uint32* SecondaryData;
    int32 NumBits;
    int32 MaxBits;
};

struct FElement
{
    wchar_t* Text;
    uint8 unknown_08[0x18];
};

struct FSparseSet
{
    TArray<FElement> Elements;
    FBitArray AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

struct FSetBitIterator
{
    int32 WordIndex;
    uint32 Mask;
    const FBitArray* Array;
    uint32 UnvisitedBitMask;
    int32 CurrentBitIndex;
    int32 BaseBitIndex;
};

struct FElementIterator
{
    FSparseSet* Set;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);
void FMemoryFree(void* ptr);
static inline const uint32* BitWords(const FBitArray& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FBitArray& flags = *it.Array;
    const uint32* words = BitWords(flags);
    int32 lastWord = (flags.NumBits - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = flags.NumBits;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > flags.NumBits)
        it.CurrentBitIndex = flags.NumBits;
}

static __forceinline FSetBitIterator MakeBitIterator(const FBitArray& flags, int32 start)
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

static __forceinline FElementIterator MakeIterator(FSparseSet* set, int32 start)
{
    FElementIterator it;
    FSetBitIterator bits = MakeBitIterator(set->AllocationFlags, start);
    it.Set = set;
    it.Bits = bits;
    return it;
}

static __forceinline bool NotEqual(const FElementIterator& a, const FElementIterator& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline void DestructElements(FSparseSet* set)
{
    FElementIterator it = MakeIterator(set, 0);
    FElementIterator end = MakeIterator(set, set->AllocationFlags.NumBits);
    for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
    {
        FElement& element = it.Set->Elements.Data[it.Bits.CurrentBitIndex];
        if (element.Text)
            FMemoryFree(element.Text);
    }
}

FSparseSet* Unknown_1404674b0(FSparseSet* to, FSparseSet* from)
{
    if (to != from)
    {
        DestructElements(to);
        if (to->Elements.Data)
            FMemoryFree(to->Elements.Data);
        to->Elements.Data = from->Elements.Data;
        from->Elements.Data = nullptr;
        to->Elements.Num = from->Elements.Num;
        to->Elements.Max = from->Elements.Max;
        from->Elements.Num = 0;
        from->Elements.Max = 0;
        if (&to->AllocationFlags != &from->AllocationFlags)
        {
            if (!from->AllocationFlags.SecondaryData)
                FMemory_Memcpy(to->AllocationFlags.InlineData, from->AllocationFlags.InlineData, sizeof(to->AllocationFlags.InlineData));
            if (to->AllocationFlags.SecondaryData)
                FMemoryFree(to->AllocationFlags.SecondaryData);
            to->AllocationFlags.SecondaryData = from->AllocationFlags.SecondaryData;
            from->AllocationFlags.SecondaryData = nullptr;
            to->AllocationFlags.NumBits = from->AllocationFlags.NumBits;
            to->AllocationFlags.MaxBits = from->AllocationFlags.MaxBits;
            from->AllocationFlags.NumBits = 0;
            from->AllocationFlags.MaxBits = 0;
        }
        to->FirstFreeIndex = from->FirstFreeIndex;
        to->NumFreeIndices = from->NumFreeIndices;
        from->NumFreeIndices = 0;
        from->FirstFreeIndex = -1;
    }
    return to;
}
