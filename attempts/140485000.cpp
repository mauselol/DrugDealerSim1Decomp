// address: 0x140485000
// name: ASubstancesAndEffects::CheckEffectTriggers
// attempt: 882 of 961 bytes right, 243 of 248 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14045a650 = 0x14045a650
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: ATriggeredDrugEffect::CheckTrigger = 0x14046e7c0
// uses: ASubstancesAndEffects::ManageLaunchList = 0x14047e3c0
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
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from);
void Unknown_14045a650(FTriggeredEffectSet* set, int32* outId, ATriggeredDrugEffect* const* element, bool* alreadyInSet);
void FindFirstSetBit(struct FSetBitIterator*);

static __forceinline void Init(FTriggeredEffectSet& set)
{
    set.Sparse.Elements.Data = nullptr;
    set.Sparse.Elements.Num = 0;
    set.Sparse.Elements.Max = 0;
    set.Sparse.Flags.SecondaryData = nullptr;
    set.Sparse.Flags.NumBits = 0;
    set.Sparse.Flags.MaxBits = 0;
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
    set.Hash.Secondary = nullptr;
    set.HashSize = 0;
}

struct FOwnedEffectSet : FTriggeredEffectSet
{
    __forceinline FOwnedEffectSet()
    {
        Init(*this);
    }
    __forceinline FOwnedEffectSet(const FOwnedEffectSet& other)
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
    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        int32*& allocation = Hash.Secondary;
        if (allocation)
            FMemoryFree(allocation);
        DestroyEffectSetElements(&Sparse);
    }
};

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static __forceinline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    int32 num = flags.NumBits;
    const uint32* words = BitWords(flags);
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

struct FEffectIterator
{
    const FTriggeredEffectSet* Set;
    FSetBitIterator Bits;
};

static __forceinline FEffectIterator begin(const FTriggeredEffectSet& set)
{
    FEffectIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, 0);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline FEffectIterator end(const FTriggeredEffectSet& set)
{
    FEffectIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, set.Sparse.Flags.NumBits);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline bool operator!=(const FEffectIterator& a, const FEffectIterator& b)
{
    int32 currentBitIndex = a.Bits.CurrentBitIndex;
    return !(currentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline void operator++(FEffectIterator& it)
{
    it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
    FindFirstSetBit(&it.Bits);
}

static __forceinline ATriggeredDrugEffect* const& operator*(const FEffectIterator& it)
{
    auto data = static_cast<const FTriggeredEffectElement*>(it.Set->Sparse.Elements.Data);
    return data[it.Bits.CurrentBitIndex].Effect;
}

static inline int32 EffectCount(const FTriggeredEffectSet& set)
{
    return set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
}

void ASubstancesAndEffects::CheckEffectTriggers(FTriggeredEffectSet& effects, int32 index)
{
    bool taken = index > 0;
    float time;
    if (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        time = gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();
    else time = 0.f;
    if (EffectCount(effects) > 0)
    {
        // NOTE: the game constructs and destroys a second set without adding any effects to it.
        FOwnedEffectSet triggered;
        FTriggeredEffectSet pending;
        Init(pending);
        for (ATriggeredDrugEffect* const& effect : effects)
        {
            effect->TakeTriggered = taken;
            effect->substanceIndexTriggering = index;
            if (effect->CheckTrigger(HealthObject, time) == true && !effect->isWorking)
            {
                int32 id;
                Unknown_14045a650(&triggered, &id, &effect, nullptr);
            }
        }
        ManageLaunchList(triggered, time);
        pending.HashSize = 0;
        DestroyEffectSetElements(&pending);
    }
}
