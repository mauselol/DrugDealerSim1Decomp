// address: 0x140478bd0
// name: ABU_UpgradeLineActor::GetMaxUpgradeLevel
// attempt: 114 of 725 bytes right, 103 of 205 instructions match
// uses: FindFirstSetBit = 0x14023f060
#include "types/FSetBitIterator.h"
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_UpgradeDetails.h"
#include <intrin.h>
void FindFirstSetBit(FSetBitIterator* it);

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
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

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Array = &flags;
    it.Mask = 1u << (start & 31);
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
    FAllocationBits AllocationFlags;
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
    it.Bits = bits;
    it.Set = &set;
    return it;
}

template <typename T>
static inline bool NotEqual(const TSetIterator<T>& a, const TSetIterator<T>& b)
{
    int32 endBit = b.Bits.CurrentBitIndex;
    return !(a.Bits.CurrentBitIndex == endBit && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}
static inline int32 HighestLevel(const ABU_UpgradeDetails* detail)
{
    int32 highest = 0;
    if (detail->ChangesSet.Num >= 1)
        for (const auto& entry : detail->ChangesSet)
            highest = entry.UpgradeLevel > highest ? entry.UpgradeLevel : highest;
    return highest;
}

int32 ABU_UpgradeLineActor::GetMaxUpgradeLevel()
{
    int32 best = 0;
    if (UpgradesSettings.Num >= 1)
    for (const FBU_ObjectsToDetailsBridge& setting : UpgradesSettings)
    {
        const TSetView<ABU_UpgradeDetails*>& details = *(const TSetView<ABU_UpgradeDetails*>*)setting.UpgradeDetails_raw;
        const TSetView<void*>& meshes = *(const TSetView<void*>*)setting.TargetStaticMeshes_raw;
        if (meshes.Elements.Num - meshes.NumFreeIndices < 1 || details.Elements.Num - details.NumFreeIndices < 1)
            continue;
        TSetIterator<ABU_UpgradeDetails*> it = MakeSetIterator(details, 0);
        TSetIterator<ABU_UpgradeDetails*> end = MakeSetIterator(details, details.AllocationFlags.NumBits);
        for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            ABU_UpgradeDetails* detail = it.Set->Elements.Data[it.Bits.CurrentBitIndex].Value;
            int32 highest = HighestLevel(detail);
            best = highest > best ? highest : best;
        }
    }
    return best;
}
