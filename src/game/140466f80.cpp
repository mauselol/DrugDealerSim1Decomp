// address: 0x140466f80
// name: sub_140466f80
// Copy assignment of a map: empties it, sizes it for the other map and adds each pair.
// uses: FindFirstSetBit = 0x14023f060
// uses: sub_1404745f0 = 0x1404745f0
// uses: Emplace = 0x14045af80
#include "core.h"
#include <intrin.h>

struct FElement
{
    uint8 Pair[0x18];
    int32 HashNextId;
    int32 HashIndex;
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

struct FHashAllocator
{
    int32 Inline;
    uint8 unknown_004[0x4];
    int32* Secondary;
};

struct FStringIntMap
{
    FSparseSet Elements;
    FHashAllocator Hash;
    int32 HashSize;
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
    const FStringIntMap* Set;
    FSetBitIterator Bits;
};


void FindFirstSetBit(FSetBitIterator* it);
void sub_1404745f0(void* map, int32 expected);
void Emplace(FStringIntMap* set, int32* outId, const void* pair, bool* alreadyInSet);

static inline const uint32* BitWords(const FBitArray& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FBitArray& flags = *it.Array;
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

static inline FElementIterator MakeElementIterator(const FStringIntMap* set)
{
    FElementIterator it;
    it.Bits = MakeBitIterator(set->Elements.AllocationFlags, 0);
    it.Set = set;
    return it;
}

FStringIntMap* sub_140466f80(FStringIntMap* to, const FStringIntMap* from)
{
    if (to != from)
    {
        sub_1404745f0(to, from->Elements.Elements.Num - from->Elements.NumFreeIndices);
        for (FElementIterator it = MakeElementIterator(from); it.Bits.CurrentBitIndex < it.Bits.Array->NumBits;)
        {
            int32 id;
            Emplace(to, &id, &it.Set->Elements.Elements.Data[it.Bits.CurrentBitIndex], nullptr);
            it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
            FindFirstSetBit(&it.Bits);
        }
    }
    return to;
}
