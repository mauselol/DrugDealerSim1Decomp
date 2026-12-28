// address: 0x140466a60
// name: sub_140466a60
// Copy assignment of a set of pointers: empties it, sizes it for the other set and adds each element.
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: Unknown_140488e30 = 0x140488e30
// uses: Unknown_14045a650 = 0x14045a650
#include "core.h"
#include <intrin.h>

struct FElement
{
    void* Key;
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

struct FTriggeredEffectSet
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
    const FTriggeredEffectSet* Set;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);
void ResizeSetElements(void* elements, int32 num);
void ResizeBitArray(FBitArray* bits, int32 previousMax);
struct FSet;                    // any set of pointers
void Unknown_140488e30(FSet* set);
void Unknown_14045a650(FTriggeredEffectSet* set, int32* outId, void* const* element, bool* alreadyInSet);

static inline int32* GetAllocation(FHashAllocator* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((uint64)hash->Secondary | (inlineMask & (uint64)&hash->Inline));
}

static inline int32& Bucket(FTriggeredEffectSet* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & (set->HashSize - 1)];
}

static inline int32& BucketWide(FTriggeredEffectSet* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & ((int64)set->HashSize - 1)];
}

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

static inline uint32 CountLeadingZeros(uint32 value)
{
    unsigned long bit;
    if (_BitScanReverse(&bit, value))
        return 31 - bit;
    return 32;
}

static inline uint32 GetNumberOfHashBuckets(uint32 num)
{
    if (num >= 4)
    {
        uint32 value = num / 2 + 8;
        int32 mask = (int32)(CountLeadingZeros(value) << 26) >> 31;
        return 1 << ((32 - CountLeadingZeros(value - 1)) & ~mask);
    }
    return 1;
}

static inline void Empty(FTriggeredEffectSet* set, int32 num)
{
    set->Elements.Elements.Num = 0;
    if (set->Elements.Elements.Max != num)
        ResizeSetElements(set, num);
    set->Elements.FirstFreeIndex = -1;
    set->Elements.NumFreeIndices = 0;
    FBitArray* bits = &set->Elements.AllocationFlags;
    bits->NumBits = 0;
    int32 maxBits = (num + 31) / 32 * 32;
    if (bits->MaxBits != maxBits)
    {
        bits->MaxBits = maxBits;
        ResizeBitArray(bits, 0);
    }
}

static inline void Reset(FTriggeredEffectSet* set, int32 num)
{
    Empty(set, num);
    int32 size = GetNumberOfHashBuckets(num);
    if (!(num > 0 && (!set->HashSize || set->HashSize < size || set->HashSize > size)))
    {
        for (int32 i = 0, count = set->HashSize; i < count; ++i)
            Bucket(set, i) = -1;
    }
    else
    {
        set->HashSize = size;
        // The game has one copy of this for every set of pointers.
        Unknown_140488e30(reinterpret_cast<FSet*>(set));
    }
}

static inline FElementIterator MakeElementIterator(const FTriggeredEffectSet* set)
{
    FElementIterator it;
    it.Bits = MakeBitIterator(set->Elements.AllocationFlags, 0);
    it.Set = set;
    return it;
}

FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from)
{
    if (to != from)
    {
        TArray<FElement> elements = from->Elements.Elements; // NOTE: only a copy of the array gives these bytes
        Reset(to, elements.Num - from->Elements.NumFreeIndices);
        for (FElementIterator it = MakeElementIterator(from); it.Bits.CurrentBitIndex < it.Bits.Array->NumBits;)
        {
            int32 id;
            Unknown_14045a650(to, &id, &it.Set->Elements.Elements.Data[it.Bits.CurrentBitIndex].Key, nullptr);
            it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
            FindFirstSetBit(&it.Bits);
        }
    }
    return to;
}
