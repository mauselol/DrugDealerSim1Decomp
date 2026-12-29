// address: 0x14047e3c0
// name: ASubstancesAndEffects::ManageLaunchList
// uses: FindFirstSetBit = 0x14023f060
// uses: ATriggeredDrugEffect::ValidatePTRS = 0x140494d40
// uses: ATriggeredDrugEffect::OnPureEffectInit = 0x1404ace10
// uses: FMemoryFree = 0x1404ec100
// uses: DestroyEffectSetElements = 0x140465c80
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

void FindFirstSetBit(FSetBitIterator* it);
void FMemoryFree(void* ptr);
void DestroyEffectSetElements(void* elements);

// A set passed by value, which the function destroys, as in 0x1404778a0.
struct FOwnedEffectSet : FTriggeredEffectSet
{
    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        int32*& allocation = Hash.Secondary;
        if (allocation)
            FMemoryFree(allocation);
        DestroyEffectSetElements(this);
    }
};

struct FEffectSetIterator
{
    const FTriggeredEffectSet* Set;
    FSetBitIterator Bits;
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

static __forceinline FEffectSetIterator begin(const FTriggeredEffectSet& set)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, 0);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline FEffectSetIterator end(const FTriggeredEffectSet& set)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, set.Sparse.Flags.NumBits);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline bool operator!=(const FEffectSetIterator& a, const FEffectSetIterator& b)
{
    int32 currentBitIndex = a.Bits.CurrentBitIndex;
    return !(currentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline void operator++(FEffectSetIterator& it)
{
    it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
    FindFirstSetBit(&it.Bits);
}

static __forceinline ATriggeredDrugEffect* const& operator*(const FEffectSetIterator& it)
{
    auto data = static_cast<const FTriggeredEffectElement*>(it.Set->Sparse.Elements.Data);
    return data[it.Bits.CurrentBitIndex].Effect;
}

static __forceinline int32 Count(const FTriggeredEffectSet& set)
{
    return set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
}

void ASubstancesAndEffects::ManageLaunchList(FOwnedEffectSet launchList, float launchTime)
{
    if (Count(launchList) > 0)
    {
        for (ATriggeredDrugEffect* const& effect : launchList)
        {
            bool canLaunch = true;
            if (Count(*reinterpret_cast<const FTriggeredEffectSet*>(effect->StartBlockList_raw)) > 0)
            {
                const FTriggeredEffectSet& blockList = *reinterpret_cast<const FTriggeredEffectSet*>(effect->StartBlockList_raw);
                for (ATriggeredDrugEffect* const& blocker : blockList)
                    if (blocker->isWorking == true)
                        canLaunch = false;
            }
            if (canLaunch == true)
            {
                effect->LastTriggeredTime = launchTime;
                ATriggeredDrugEffect* target = effect;
                if (!target->rootHandler)
                    target->ValidatePTRS();
                target->EffectStartRootTime = target->rootHandler->selfTimer;
                target->InnerEffectTimer = 0.0f;
                target->isWorking = true;
                target->tickTime = 0.0f;
                target->framesPassed = 0;
                target->nonCalcFramesCount = 0;
                target->DrugSessionRun = true;
                target->OnPureEffectInit();
            }
        }
    }
}
