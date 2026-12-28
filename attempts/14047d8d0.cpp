// address: 0x14047d8d0
// name: AHumanoidActor::IsSubstanceEffective
// attempt: 524 of 564 bytes right, 164 of 167 instructions match
// uses: FindFirstSetBit = 0x14023f060
#include "types/AHumanoidActor.h"
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>
struct FBitArray
{
    uint32 InlineData[4];
    uint32* SecondaryData;
    int32 NumBits;
    int32 MaxBits;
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
    it.Mask = 1u << (start & 31);
    it.WordIndex = start >> 5;
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

template <typename T>
struct TSetView
{
    struct FElement
    {
        T Value;
        int32 HashNextId;
        int32 HashIndex;
    };

    TArray<FElement> Elements;
    FBitArray AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    uint8 Hash[0x18];
};

template <typename T>
struct TSetIterator
{
    const TSetView<T>* Set;
    FSetBitIterator Bits;
};

template <typename T>
static __forceinline TSetIterator<T> MakeSetIterator(const TSetView<T>& set, int32 start)
{
    TSetIterator<T> it;
    FSetBitIterator bits = MakeBitIterator(set.AllocationFlags, start);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

template <typename T>
static inline bool NotEqual(const TSetIterator<T>& a, const TSetIterator<T>& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}
bool AHumanoidActor::IsSubstanceEffective(int32 index)
{
    typedef TSetView<UAbsorbedSubstanceComp*> FSubstanceSet;
    if (*(const int32*)(inBodySubstances_raw + 0x8) - *(const int32*)(inBodySubstances_raw + 0x34) > 0)
    {
        const FSubstanceSet& substances = *(const FSubstanceSet*)inBodySubstances_raw;
        TSetIterator<UAbsorbedSubstanceComp*> it = MakeSetIterator(substances, 0);
        TSetIterator<UAbsorbedSubstanceComp*> end = MakeSetIterator(substances, substances.AllocationFlags.NumBits);
        for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            UAbsorbedSubstanceComp* substance = it.Set->Elements.Data[it.Bits.CurrentBitIndex].Value;
            if (substance->substanceIndex == index && substance->stillEffective == true)
                return true;
        }
    }
    return false;
}
