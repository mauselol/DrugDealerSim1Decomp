// address: 0x140485000
// name: ASubstancesAndEffects::CheckEffectTriggers
// attempt: 781 of 961 bytes right, 236 of 248 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14045a650 = 0x14045a650
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: ATriggeredDrugEffect::CheckTrigger = 0x14046e7c0
// uses: sub_14047e3c0 = 0x14047e3c0
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: FMemoryFree = 0x1404ec100
// uses: gNextSingleton = 0x142dab208
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include <intrin.h>

extern UNextSingleton* gNextSingleton;
void FMemoryFree(void*);
void DestroyEffectSetElements(void*);
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet*, const FTriggeredEffectSet*);
void Unknown_14045a650(FTriggeredEffectSet*, int32*, ATriggeredDrugEffect* const*, bool*);
void FindFirstSetBit(struct FSetBitIterator*);

static __forceinline void InitEffectSet(FTriggeredEffectSet& set)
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

namespace
{
struct FEffectSet : FTriggeredEffectSet
{
    __forceinline FEffectSet()
    {
        Sparse.Elements.Data = 0;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        Sparse.Flags.SecondaryData = 0;
        Sparse.Flags.NumBits = 0;
        Sparse.Flags.MaxBits = 0;
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = 0;
        HashSize = 0;
    }
    __forceinline FEffectSet(const FEffectSet& other)
    {
        Sparse.FirstFreeIndex = -1;
        Sparse.Elements.Data = 0;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        Sparse.Flags.SecondaryData = 0;
        Sparse.Flags.NumBits = 0;
        Sparse.Flags.MaxBits = 0;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = 0;
        HashSize = 0;
        sub_140466a60(this, &other);
    }
    __forceinline ~FEffectSet()
    {
        HashSize = 0;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        DestroyEffectSetElements(this);
    }
};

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


extern "C" void sub_14047e3c0(ASubstancesAndEffects*, FEffectSet, float);

void ASubstancesAndEffects::CheckEffectTriggers(FTriggeredEffectSet& effects, int32 index)
{
    bool taken = index > 0;
    float time;
    if (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        time = gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();
    else time = 0.f;
    if (EffectCount(effects) > 0)
    {
        FEffectSet triggered;
        FTriggeredEffectSet pending;
        InitEffectSet(pending);
        {
            FEffectIterator it = MakeIterator(effects, MakeBitIterator(effects.Sparse.Flags, 0));
            FEffectIterator end = MakeIterator(effects, MakeBitIterator(effects.Sparse.Flags, effects.Sparse.Flags.NumBits));
            while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
                   it.Bits.Array != end.Bits.Array || it.Set != end.Set)
            {
                auto& effect = ((FTriggeredEffectElement*)it.Set->Sparse.Elements.Data)[it.Bits.CurrentBitIndex].Effect;
                effect->TakeTriggered = taken;
                effect->substanceIndexTriggering = index;
                if (effect->CheckTrigger(HealthObject, time) == true && !effect->isWorking)
                {
                    int32 id;
                    Unknown_14045a650(&triggered, &id, &effect, nullptr);
                }
                Advance(it.Bits);
            }
        }
        sub_14047e3c0(this, triggered, time);
        // NOTE: the game also constructs and destroys a second set that stays empty.
        pending.HashSize = 0;
        DestroyEffectSetElements(&pending);
    }
}
