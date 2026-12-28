// address: 0x1404748d0
// name: Unknown_1404748d0
// attempt: 22 of 404 bytes right, 32 of 122 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246d00
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"
#include <intrin.h>

struct FElement
{
    void* Data;
    uint8 unknown_8[0x18];
};

struct FBitArray
{
    uint32 InlineData[4];
    uint32* SecondaryData;
    int32 NumBits;
    int32 MaxBits;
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

void FindFirstSetBit(FSetBitIterator* it);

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

struct FElementIterator
{
    FSparseSet* Set;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);
void ResizeSetElements(TArray<FElement>* elements, int32 newMax);
void ResizeBitArray(FBitArray* bits, int32 prevMax);
void FMemoryFree(void* ptr);

static inline FElementIterator MakeIterator(FSparseSet* set, const FSetBitIterator& bits)
{
    FElementIterator it = { set, bits };
    return it;
}
void Unknown_1404748d0(FSparseSet* set, int32 slack)
{
    for (FElementIterator it = MakeIterator(set, MakeBitIterator(set->AllocationFlags, 0));
         it.Bits.CurrentBitIndex < it.Bits.Array->NumBits;)
    {
        FElement& element = it.Set->Elements.Data[it.Bits.CurrentBitIndex];
        if (element.Data)
            FMemoryFree(element.Data);
        it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
        FindFirstSetBit(&it.Bits);
    }
    set->Elements.Num = 0;
    if (set->Elements.Max != slack)
        ResizeSetElements(&set->Elements, slack);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    int32 newMaxBits = (slack + 31) / 32 * 32;
    FBitArray& flags = set->AllocationFlags;
    flags.NumBits = 0;
    if (flags.MaxBits != newMaxBits)
    {
        flags.MaxBits = newMaxBits;
        ResizeBitArray(&flags, 0);
    }
}
