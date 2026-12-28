// address: 0x14048d250
// name: AHumanoidActor::SaveDataSnapshot
// attempt: 637 of 986 bytes right, 195 of 254 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: UAddictionComp::StoreSaveData = 0x140490530
// uses: UAbsorbedSubstanceComp::StoreSaveData = 0x140490670
#include "types/AHumanoidActor.h"
#include "types/UEB_BodyHealth.h"
#include "types/UAddictionComp.h"
#include "types/UAbsorbedSubstanceComp.h"
#include <intrin.h>

void TArrayFloatResizeGrow(void* arr, int32 prevNum);

static inline void AddZero(TArray<float>& arr)
{
    int32 index = arr.Num++;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(&arr, index);
    arr.Data[index] = 0.0f;
}

struct FSubstanceElement
{
    UAbsorbedSubstanceComp* Value;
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

struct FSubstanceSet
{
    TArray<FSubstanceElement> Elements;
    FBitArray AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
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

static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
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

struct FSubstanceIterator
{
    const FSubstanceSet* Set;
    FSetBitIterator Bits;
};

static inline int32 SubstanceCount(const FSubstanceSet& set)
{
    return set.Elements.Num - set.NumFreeIndices;
}

static inline FSubstanceIterator MakeIterator(const FSubstanceSet& set, const FSetBitIterator& bits)
{
    FSubstanceIterator it = { &set, bits };
    return it;
}

void AHumanoidActor::SaveDataSnapshot()
{
    for (int32 i = SaveSpace0.Num; i < 50; ++i)
        AddZero(SaveSpace0);
    SaveSpace0.Data[0] = 1.0f;
    SaveSpace0.Data[1] = bodyHealth->nervousSystem;
    SaveSpace0.Data[2] = bodyHealth->digestiveSystem;
    SaveSpace0.Data[3] = bodyHealth->urinaryTract;
    SaveSpace0.Data[4] = bodyHealth->liver;
    SaveSpace0.Data[5] = bodyHealth->kidneys;
    SaveSpace0.Data[6] = bodyHealth->circulatory;
    SaveSpace0.Data[7] = bodyHealth->respiratory;
    SaveSpace0.Data[8] = bodyHealth->heart;
    AddictionData->StoreSaveData(&SaveSpace1);
    ToleranceData->StoreSaveData(&SaveSpace2);

    int32 count = SubstanceCount(*(const FSubstanceSet*)inBodySubstances_raw);
    const int32 stride = 135;
    for (int32 i = SaveSpace3.Num; i < 1 + count * stride; ++i)
        AddZero(SaveSpace3);
    SaveSpace3.Data[0] = (float)count;
    if (count > 0)
    {
        int32 index = 0;
        const FSubstanceSet& substances = *(const FSubstanceSet*)inBodySubstances_raw;
        FSubstanceIterator it = MakeIterator(substances, MakeBitIterator(substances.AllocationFlags, 0));
        FSubstanceIterator end = MakeIterator(substances,
            MakeBitIterator(substances.AllocationFlags, substances.AllocationFlags.NumBits));
        while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
               it.Bits.Array != end.Bits.Array || it.Set != end.Set)
        {
            it.Set->Elements.Data[it.Bits.CurrentBitIndex].Value->StoreSaveData(&SaveSpace3, 1 + index * stride);
            ++index;
            Advance(it.Bits);
        }
    }
    if (SomeDebugInteger > 0)
        ++SomeDebugInteger;
}
