// address: 0x140470690
// name: ASubstancesAndEffects::ClassInit
// uses: USDB_BodyHealthComp_InitBucketAsFactors = 0x14047bc60
// uses: USDB_BodyHealthComp_InitBucketAsMinClamp = 0x14047c040
// uses: USDB_BodyHealthComp::InitBucketAsMinClamp = 0x14047be50
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "types/ASubstancesAndEffects.h"
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include "types/USDB_BodyHealthComp.h"
#include <intrin.h>

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);
void USDB_BodyHealthComp_InitBucketAsFactors(USDB_BodyHealthComp* self);

struct Unknown_14047c040Class;
void USDB_BodyHealthComp_InitBucketAsMinClamp(Unknown_14047c040Class* self);
void FindFirstSetBit(struct FSetBitIterator* it);

static __forceinline void Init(FTriggeredEffectSet& set)
{
    set.Sparse.Elements.Data = 0;
    set.Sparse.Elements.Num = 0;
    set.Sparse.Elements.Max = 0;
    set.Sparse.Flags.SecondaryData = 0;
    set.Sparse.Flags.NumBits = 0;
    set.Sparse.Flags.MaxBits = 0;
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
    set.Hash.Secondary = 0;
    set.HashSize = 0;
}

static __forceinline void Destroy(FTriggeredEffectSet& set)
{
    set.HashSize = 0;
    if (set.Hash.Secondary)
        FMemoryFree(set.Hash.Secondary);
    set.Sparse.Elements.Num = 0;
    if (set.Sparse.Elements.Max != 0)
        ResizeSetElements(&set.Sparse.Elements, 0);
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
    set.Sparse.Flags.NumBits = 0;
    if (set.Sparse.Flags.MaxBits != 0)
    {
        set.Sparse.Flags.MaxBits = 0;
        ResizeBitArray(&set.Sparse.Flags, 0);
    }
    if (set.Sparse.Flags.SecondaryData)
        FMemoryFree(set.Sparse.Flags.SecondaryData);
    if (set.Sparse.Elements.Data)
        FMemoryFree(set.Sparse.Elements.Data);
}


static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
}

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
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

struct FEffectIterator
{
    const FTriggeredEffectSet* Set;
    FSetBitIterator Bits;
};

static inline FEffectIterator MakeIterator(const FTriggeredEffectSet& set, const FSetBitIterator& bits)
{
    FEffectIterator it = { &set, bits };
    return it;
}

static inline int32 EffectCount(const FTriggeredEffectSet& set)
{
    return set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
}

void ASubstancesAndEffects::ClassInit()
{
    USDB_BodyHealthComp_InitBucketAsFactors(FactorDefaults);
    USDB_BodyHealthComp_InitBucketAsMinClamp((Unknown_14047c040Class*)MinValues);
    MaxValues->InitBucketAsMinClamp();
    for (int32 i = 1; i <= MaxSubstances; ++i)
    {
        FTriggeredEffectSet effects;
        Init(effects);
        GetTriggeredEffectsByIndex(i, effects);
        if (EffectCount(effects) > 0)
        {
            FEffectIterator it = MakeIterator(effects, MakeBitIterator(effects.Sparse.Flags, 0));
            FEffectIterator end = MakeIterator(effects, MakeBitIterator(effects.Sparse.Flags, effects.Sparse.Flags.NumBits));
            while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
                   it.Bits.Array != end.Bits.Array || it.Set != end.Set)
            {
                Advance(it.Bits);
            }
        }
        Destroy(effects);
    }
}
