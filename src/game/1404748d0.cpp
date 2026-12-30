// address: 0x1404748d0
// name: sub_1404748d0
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeElements32 = 0x140246d00
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

void FMemoryFree(void* ptr);

namespace {
// Destroying an element destroys the string inside it, as in Unreal.
struct FOwnedString
{
    TArray<wchar_t> Text;
    __forceinline ~FOwnedString()
    {
        if (Text.Data)
            FMemoryFree(Text.Data);
    }
};

struct FElement
{
    FOwnedString String;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
    __forceinline ~FElement() {}
};
}

struct FSparseSet
{
    TArray<FElement> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

void FindFirstSetBit(FSetBitIterator* it);

static __forceinline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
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

void ResizeElements32(void* elements, int32 newMax);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

static __forceinline void Next(FElementIterator& it)
{
    it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
    FindFirstSetBit(&it.Bits);
}

static __forceinline void EmptyBits(FAllocationBits& flags, int32 expectedBits)
{
    flags.NumBits = 0;
    int32 newMax = (expectedBits + 31) / 32 * 32;
    if (flags.MaxBits != newMax)
    {
        flags.MaxBits = newMax;
        ResizeBitArray(&flags, 0);
    }
}

// Empties a TMap<FString, pointer>: frees every key string, then makes room for the expected number of elements.
void sub_1404748d0(void* map, int32 expected)
{
    FSparseSet* set = (FSparseSet*)map;
    FSetBitIterator bits = MakeBitIterator(set->Flags, 0);
    FElementIterator it;
    it.Bits = bits;
    it.Set = set;
    for (; it.Bits.CurrentBitIndex < it.Bits.Array->NumBits; Next(it))
    {
        FElement& element = it.Set->Elements.Data[it.Bits.CurrentBitIndex];
        element.~FElement();
    }
    set->Elements.Num = 0;
    if (set->Elements.Max != expected)
        ResizeElements32(set, expected);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(set->Flags, expected);
}
