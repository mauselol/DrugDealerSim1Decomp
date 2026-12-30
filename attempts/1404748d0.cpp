// address: 0x1404748d0
// name: Unknown_1404748d0
// attempt: 219 of 404 bytes right, 104 of 122 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246d00
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "types/FSetBitIterator.h"
#include "core.h"
#include <intrin.h>

struct FElement
{
    void* Data;
    uint8 unknown_8[0x18];
};

struct FSparseSet
{
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

void FindFirstSetBit(FSetBitIterator* it);

static __forceinline const uint32* BitWords(const FAllocationBits& flags)
{
    int32 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static __forceinline void SeekSetBit(FSetBitIterator& it)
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

struct FElementIterator
{
    FSparseSet* Set;
    FSetBitIterator Bits;
};

void ResizeSetElements(TArray<FElement>* elements, int32 newMax);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);

static __forceinline FElement& GetElement(FSparseSet* set, int32 index)
{
    return set->Elements.Data[index];
}

static __forceinline void DestroyElement(FElement& element)
{
    if (element.Data)
        FMemoryFree(element.Data);
}

void Unknown_1404748d0(FSparseSet* set, int32 slack)
{
    FSetBitIterator bits = MakeBitIterator(set->AllocationFlags, 0);
    FElementIterator it;
    it.Bits = bits;
    it.Set = set;
    for (; it.Bits.CurrentBitIndex < it.Bits.Array->NumBits;)
    {
        DestroyElement(GetElement(set, it.Bits.CurrentBitIndex));
        it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
        FindFirstSetBit(&it.Bits);
    }
    set->Elements.Num = 0;
    if (set->Elements.Max != slack)
        ResizeSetElements(&set->Elements, slack);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    FAllocationBits* flags = &set->AllocationFlags;
    int32 newMaxBits = (slack + 31) / 32 * 32;
    flags->NumBits = 0;
    if (flags->MaxBits != newMaxBits)
    {
        flags->MaxBits = newMaxBits;
        ResizeBitArray(flags, 0);
    }
}
