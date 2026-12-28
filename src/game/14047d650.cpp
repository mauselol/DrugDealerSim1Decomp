// address: 0x14047d650
// name: AHumanoidActor::IsSubstanceBeingAbsorbed
// uses: FindFirstSetBit = 0x14023f060
#include "types/AHumanoidActor.h"
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>

struct FSetElement
{
    UAbsorbedSubstanceComp* Value;                              // 0x0
    int32 HashNextId;                                           // 0x8
    int32 HashIndex;                                            // 0xc
};

struct FBitArray
{
    uint32 InlineData[4];                                       // 0x0
    uint32* SecondaryData;                                      // 0x10
    int32 NumBits;                                              // 0x18
    int32 MaxBits;                                              // 0x1c
};

struct FSparseSet
{
    TArray<FSetElement> Elements;                               // 0x0
    FBitArray AllocationFlags;                                  // 0x10
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

struct FHashAllocator
{
    int32 Inline;                                               // 0x0
    uint8 unknown_004[0x4];
    int32* Secondary;                                           // 0x8
};

struct FSet
{
    FSparseSet Elements;                                        // 0x0
    FHashAllocator Hash;                                        // 0x38
    int32 HashSize;                                             // 0x48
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
    FSet* Set;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);

// Reconstructs Unreal's inline-or-secondary bit storage; the mask picks InlineData when SecondaryData is null.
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

static __forceinline FElementIterator MakeElementIterator(FSet* set, int32 start)
{
    FElementIterator it;
    it.Bits = MakeBitIterator(set->Elements.AllocationFlags, start);
    it.Set = set;
    return it;
}

bool AHumanoidActor::IsSubstanceBeingAbsorbed(int32 index, float time)
{
    if (reinterpret_cast<FSet*>(inBodySubstances_raw)->Elements.Elements.Num -
            reinterpret_cast<FSet*>(inBodySubstances_raw)->Elements.NumFreeIndices > 0)
    {
        FSet* set = reinterpret_cast<FSet*>(inBodySubstances_raw);
        FElementIterator it = MakeElementIterator(set, 0);
        FElementIterator end = MakeElementIterator(set, set->Elements.AllocationFlags.NumBits);
        // This long end test matches Unreal's element-iterator end comparison.
        for (; it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex || it.Bits.Array != end.Bits.Array || it.Set != end.Set;)
        {
            UAbsorbedSubstanceComp* substance = it.Set->Elements.Elements.Data[it.Bits.CurrentBitIndex].Value;
            if (substance->substanceIndex == index &&
                time >= substance->takenTime &&
                time < substance->takenTime + substance->calcRateAbsorption * (1.0f / 24.0f))
                return true;
            it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
            FindFirstSetBit(&it.Bits);
        }
    }
    return false;
}
