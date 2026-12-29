// address: 0x140474730
// name: FreeIntStringMap
// attempt: 258 of 405 bytes right, 98 of 122 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246d00
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "types/FSetBitIterator.h"
#include "core.h"
#include <intrin.h>

struct FElement
{
    int32 Key;
    void* String;
    uint8 unknown_10[0x10];
};

struct FSparseSet
{
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

void FindFirstSetBit(FSetBitIterator* it);

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    int32 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = BitWords(flags);
    int32 lastWord = (flags.NumBits - 1) / 32;
    uint32 remaining;
    remaining = words[it.WordIndex] & it.UnvisitedBitMask;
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
        auto wordIndexValue = it.WordIndex;
        remaining = words[wordIndexValue];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > flags.NumBits)
        it.CurrentBitIndex = flags.NumBits;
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

struct FElementIterator
{
    FSparseSet* Set;
    FSetBitIterator Bits;
};

void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);

void FreeIntStringMap(FSparseSet* set, int32 slack)
{
    FSetBitIterator bits = MakeBitIterator(set->AllocationFlags, 0);
    FElementIterator it;
    it.Bits = bits;
    it.Set = set;
    for (; it.Bits.CurrentBitIndex < it.Bits.Array->NumBits;)
    {
        FElement& element = it.Set->Elements.Data[it.Bits.CurrentBitIndex];
        if (element.String)
            FMemoryFree(element.String);
        it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
        FindFirstSetBit(&it.Bits);
    }
    set->Elements.Num = 0;
    if (set->Elements.Max != slack)
        ResizeSetElements(set, slack);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    int32 newMaxBits = (slack + 31) / 32 * 32;
    set->AllocationFlags.NumBits = 0;
    if (set->AllocationFlags.MaxBits != newMaxBits)
    {
        set->AllocationFlags.MaxBits = newMaxBits;
        ResizeBitArray(&set->AllocationFlags, 0);
    }
}
