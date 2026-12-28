// address: 0x140489920
// name: Unknown_140489920
// attempt: 384 of 652 bytes right, 168 of 193 instructions match
// Rebuilds the hash of a set of 24 byte elements keyed by a pointer.
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeInlineHash = 0x1402466c0
// uses: FMemory_Realloc = 0x1404f8bd0
#include "core.h"
#include <intrin.h>

struct FElement
{
    const void* Key;
    uint8 unknown_08[0x8];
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

struct FSet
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
    FSet* Set;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);
void ResizeInlineHash(FHashAllocator* hash, int32 previousNum, int32 newNum, uint64 size);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

static inline int32* GetAllocation(FHashAllocator* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((uint64)hash->Secondary | (inlineMask & (uint64)&hash->Inline));
}

static inline int32& Bucket(FSet* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & (set->HashSize - 1)];
}

static inline int32& GetTypedHash(FSet* set, int32 i)
{
    int64 mask = (int64)set->HashSize - 1;
    return GetAllocation(&set->Hash)[mask & i];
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

static __forceinline uint32 HashCombine(uint32 a, uint32 c)
{
    uint32 b = 0x9e3779b9;
    a += 0x9e3779b9;
    a -= b; a -= c; a ^= (c >> 13);
    b -= c; b -= a; b ^= (a << 8);
    c -= a; c -= b; c ^= (b >> 13);
    a -= b; a -= c; a ^= (c >> 12);
    b -= c; b -= a; b ^= (a << 16);
    c -= a; c -= b; c ^= (b >> 5);
    a -= b; a -= c; a ^= (c >> 3);
    b -= c; b -= a; b ^= (a << 10);
    c -= a; c -= b; c ^= (b >> 15);
    return c;
}

static inline uint32 PointerHash(const void* const& key)
{
    return HashCombine((uint32)((uint64)key >> 4), 0);
}

static inline void HashElement(FSet* set, int32 id, FElement& element)
{
    element.HashIndex = PointerHash(element.Key) & (set->HashSize - 1);
    element.HashNextId = GetTypedHash(set, element.HashIndex);
    GetTypedHash(set, element.HashIndex) = id;
}

void Unknown_140489920(FSet* set)
{
    FHashAllocator* hash = &set->Hash;
    if (hash->Secondary)
        hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0);
    int32 size = set->HashSize;
    if (size)
    {
        ResizeInlineHash(&set->Hash, 0, size, sizeof(int32));
        for (int32 i = 0; i < size; ++i)
            Bucket(set, i) = -1;
        FElementIterator it;
        it.Bits = MakeBitIterator(set->Elements.AllocationFlags, 0);
        it.Set = set;
        while (it.Bits.CurrentBitIndex < it.Bits.Array->NumBits)
        {
            int32 id = it.Bits.CurrentBitIndex;
            HashElement(set, id, it.Set->Elements.Elements.Data[id]);
            it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
            FindFirstSetBit(&it.Bits);
        }
    }
}
