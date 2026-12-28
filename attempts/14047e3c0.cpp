// address: 0x14047e3c0
// name: ASubstancesAndEffects::ManageLaunchList
// attempt: 562 of 1270 bytes right, 226 of 340 instructions match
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
    int32 baseBitIndex = it.BaseBitIndex;
    it.CurrentBitIndex = baseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBeginBitIterator(const FAllocationBits& flags)
{
    FSetBitIterator it;
    it.WordIndex = 0;
    it.Mask = 1u;
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u;
    it.CurrentBitIndex = 0;
    it.BaseBitIndex = 0;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static __forceinline FSetBitIterator MakeEndBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static __forceinline FEffectSetIterator MakeBeginIterator(const FTriggeredEffectSet* set)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeBeginBitIterator(set->Sparse.Flags);
    it.Set = set;
    it.Bits = bits;
    return it;
}

static __forceinline FEffectSetIterator MakeEndIterator(const FTriggeredEffectSet* set, int32 start)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeEndBitIterator(set->Sparse.Flags, start);
    it.Set = set;
    it.Bits = bits;
    return it;
}

static __forceinline bool NotEqual(const FEffectSetIterator& a, const FEffectSetIterator& b)
{
    int32 currentBitIndex = a.Bits.CurrentBitIndex;
    return !(currentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

void ASubstancesAndEffects::ManageLaunchList(FTriggeredEffectSet& launchList, float launchTime)
{
    if (launchList.Sparse.Elements.Num - launchList.Sparse.NumFreeIndices > 0)
    {
        FEffectSetIterator it = MakeBeginIterator(&launchList);
        FEffectSetIterator end = MakeEndIterator(&launchList, launchList.Sparse.Flags.NumBits);
        for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            auto data = static_cast<const FTriggeredEffectElement*>(it.Set->Sparse.Elements.Data);
            ATriggeredDrugEffect* const& effect = data[it.Bits.CurrentBitIndex].Effect;
            bool canLaunch = true;
            if (reinterpret_cast<const FTriggeredEffectSet*>(effect->StartBlockList_raw)->Sparse.Elements.Num -
                reinterpret_cast<const FTriggeredEffectSet*>(effect->StartBlockList_raw)->Sparse.NumFreeIndices > 0)
            {
                const FTriggeredEffectSet* blockList = reinterpret_cast<const FTriggeredEffectSet*>(effect->StartBlockList_raw);
                FEffectSetIterator bit = MakeBeginIterator(blockList);
                FEffectSetIterator bend = MakeEndIterator(blockList, blockList->Sparse.Flags.NumBits);
                for (; NotEqual(bit, bend); bit.Bits.UnvisitedBitMask &= ~bit.Bits.Mask, FindFirstSetBit(&bit.Bits))
                {
                    auto bdata = static_cast<const FTriggeredEffectElement*>(bit.Set->Sparse.Elements.Data);
                    if (bdata[bit.Bits.CurrentBitIndex].Effect->isWorking == true)
                        canLaunch = false;
                }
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
    launchList.HashSize = 0;
    if (launchList.Hash.Secondary)
        FMemoryFree(launchList.Hash.Secondary);
    DestroyEffectSetElements(&launchList);
}
