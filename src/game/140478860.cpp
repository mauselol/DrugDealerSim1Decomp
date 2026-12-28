// address: 0x140478860
// name: ABU_UpgradeLineActor::GetLevelPrice
// uses: FindFirstSetBit = 0x14023f060
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_UpgradeDetails.h"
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
float ABU_UpgradeLineActor::GetLevelPrice(int32 level)
{
    typedef TSetView<ABU_UpgradeDetails*> FDetailsSet;
    float price = 0.0f;
    if (UpgradesSettings.Num >= 1) for (const FBU_ObjectsToDetailsBridge& bridge : UpgradesSettings)
    {
        if (*(const int32*)(bridge.TargetStaticMeshes_raw + 0x8) - *(const int32*)(bridge.TargetStaticMeshes_raw + 0x34) >= 1 &&
            *(const int32*)(bridge.UpgradeDetails_raw + 0x8) - *(const int32*)(bridge.UpgradeDetails_raw + 0x34) >= 1)
        {
            const FDetailsSet& details = *(const FDetailsSet*)bridge.UpgradeDetails_raw;
            TSetIterator<ABU_UpgradeDetails*> it = MakeSetIterator(details, 0);
            TSetIterator<ABU_UpgradeDetails*> end = MakeSetIterator(details, details.AllocationFlags.NumBits);
            for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
            {
                ABU_UpgradeDetails* actor = it.Set->Elements.Data[it.Bits.CurrentBitIndex].Value;
                if (actor->ChangesSet.Num < 1)
                    continue;
                for (const FBU_UpgradeDetailsStruct& change : actor->ChangesSet)
                {
                    if (change.UpgradeLevel == level)
                        price += change.Price;
                }
            }
        }
    }
    return price;
}
