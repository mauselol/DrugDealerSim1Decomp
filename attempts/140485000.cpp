// address: 0x140485000
// name: ASubstancesAndEffects::CheckEffectTriggers
// attempt: 521 of 961 bytes right, 199 of 248 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14045a650 = 0x14045a650
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: ATriggeredDrugEffect::CheckTrigger = 0x14046e7c0
// uses: sub_14047e3c0 = 0x14047e3c0
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: FMemoryFree = 0x1404ec100
// uses: gNextSingleton = 0x142dab208
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include <intrin.h>

extern UNextSingleton* gNextSingleton;
void FMemoryFree(void*);
void DestroyEffectSetElements(void*);
void sub_140466a60(FTriggeredEffectSet*, const void*);
void Unknown_14045a650(FTriggeredEffectSet*, int32*, ATriggeredDrugEffect**, bool*);
void FindFirstSetBit(struct FSetBitIterator*);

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


void sub_14047e3c0(ASubstancesAndEffects*, FTriggeredEffectSet*, float);

static __forceinline void ProcessTriggered(ASubstancesAndEffects* handler, const FTriggeredEffectSet& triggered, float time)
{
    FTriggeredEffectSet copy;
    Init(copy);
    sub_140466a60(&copy, &triggered);
    sub_14047e3c0(handler, &copy, time);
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
        FTriggeredEffectSet pending, triggered;
        Init(triggered);
        Init(pending);
        {
            FEffectIterator it = MakeIterator(effects, MakeBitIterator(effects.Bits, 0));
            FEffectIterator end = MakeIterator(effects, MakeBitIterator(effects.Bits, effects.Bits.NumBits));
            while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
                   it.Bits.Array != end.Bits.Array || it.Set != end.Set)
            {
                auto& effect = ((FEffectElement*)it.Set->Elements.Data)[it.Bits.CurrentBitIndex].Effect;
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
        ProcessTriggered(this, triggered, time);
        pending.HashSize = 0;
        DestroyEffectSetElements(&pending);
        triggered.HashSize = 0;
        if (triggered.Hash.Secondary) FMemoryFree(triggered.Hash.Secondary);
        DestroyEffectSetElements(&triggered);
    }
}
