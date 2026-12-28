// address: 0x140470690
// name: ASubstancesAndEffects::ClassInit
// uses: Unknown_14047bc60 = 0x14047bc60
// uses: Unknown_14047c040Class::Unknown_14047c040 = 0x14047c040
// uses: USDB_BodyHealthComp::InitBucketAsMinClamp = 0x14047be50
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include <intrin.h>

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(void* bits, int32 prevMax);
void FMemoryFree(void* ptr);
void Unknown_14047bc60(USDB_BodyHealthComp* self);

struct Unknown_14047c040Class
{
    void Unknown_14047c040();
};
void FindFirstSetBit(struct FSetBitIterator* it);

struct Unknown_EffectSetElements
{
    void* Data;
    int32 Num;
    int32 Max;
};

struct Unknown_EffectSetBits
{
    uint32 Inline[4];
    void* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct Unknown_EffectSetHash
{
    int32 Inline;
    void* Secondary;
};

struct FTriggeredEffectSet
{
    Unknown_EffectSetElements Elements;     // 0x0
    Unknown_EffectSetBits Bits;             // 0x10
    int32 FirstFreeIndex;                   // 0x30
    int32 NumFreeIndices;                   // 0x34
    Unknown_EffectSetHash Hash;             // 0x38
    int32 HashSize;                         // 0x48
};

static __forceinline void Init(FTriggeredEffectSet& set)
{
    set.Elements.Data = 0;
    set.Elements.Num = 0;
    set.Elements.Max = 0;
    set.Bits.Secondary = 0;
    set.Bits.NumBits = 0;
    set.Bits.MaxBits = 0;
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
    set.Hash.Secondary = 0;
    set.HashSize = 0;
}

static __forceinline void Destroy(FTriggeredEffectSet& set)
{
    set.HashSize = 0;
    if (set.Hash.Secondary)
        FMemoryFree(set.Hash.Secondary);
    set.Elements.Num = 0;
    if (set.Elements.Max != 0)
        ResizeSetElements(&set.Elements, 0);
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
    set.Bits.NumBits = 0;
    if (set.Bits.MaxBits != 0)
    {
        set.Bits.MaxBits = 0;
        ResizeBitArray(&set.Bits, 0);
    }
    if (set.Bits.Secondary)
        FMemoryFree(set.Bits.Secondary);
    if (set.Elements.Data)
        FMemoryFree(set.Elements.Data);
}

struct FSetBitIterator
{
    int32 WordIndex;
    uint32 Mask;
    const Unknown_EffectSetBits* Array;
    uint32 UnvisitedBitMask;
    int32 CurrentBitIndex;
    int32 BaseBitIndex;
};


static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
}

static inline const uint32* BitWords(const Unknown_EffectSetBits& flags)
{
    uint64 inlineMask = 0ull - (flags.Secondary == nullptr);
    return (const uint32*)((uint64)flags.Secondary | (inlineMask & (uint64)flags.Inline));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const Unknown_EffectSetBits& flags = *it.Array;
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

static __forceinline FSetBitIterator MakeBitIterator(const Unknown_EffectSetBits& flags, int32 start)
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

struct FEffectElement
{
    class ATriggeredDrugEffect* Effect;
    int32 HashNextId;
    int32 HashIndex;
};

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
    return set.Elements.Num - set.NumFreeIndices;
}

void ASubstancesAndEffects::ClassInit()
{
    Unknown_14047bc60(FactorDefaults);
    ((Unknown_14047c040Class*)MinValues)->Unknown_14047c040();
    MaxValues->InitBucketAsMinClamp();
    for (int32 i = 1; i <= MaxSubstances; ++i)
    {
        FTriggeredEffectSet effects;
        Init(effects);
        GetTriggeredEffectsByIndex(i, effects);
        if (EffectCount(effects) > 0)
        {
            FEffectIterator it = MakeIterator(effects, MakeBitIterator(effects.Bits, 0));
            FEffectIterator end = MakeIterator(effects, MakeBitIterator(effects.Bits, effects.Bits.NumBits));
            while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
                   it.Bits.Array != end.Bits.Array || it.Set != end.Set)
            {
                Advance(it.Bits);
            }
        }
        Destroy(effects);
    }
}
