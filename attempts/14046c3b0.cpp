// address: 0x14046c3b0
// name: sub_14046c3b0
// attempt: 1853 of 1893 bytes right, 501 of 506 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: AddAbsorbedSubstance = 0x14045a870
// uses: DestroyEffectSetElements = 0x140465c80
// uses: UAbsorbedSubstance::InitFactorHandler = 0x14047c120
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: UAbsorbedSubstance_StaticClass = 0x14049a240
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: gNextSingleton = 0x142dab208
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include "types/UHumanoidComponent.h"
#include "types/UAbsorbedSubstance.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include <intrin.h>

extern UNextSingleton* gNextSingleton;
void FindFirstSetBit(struct FSetBitIterator* it);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void ResizeSetElements(void* elements, int32 prevNum);
void Unknown_1402ff420(void* arr, int32 prevNum);
void AddAbsorbedSubstance(void* set, int32* outId, UAbsorbedSubstance** element, bool* alreadyIn);
void DestroyEffectSetElements(void* set);
void* UAbsorbedSubstance_StaticClass();
void FMemoryFree(void* ptr);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags, uint32 internalFlags,
                                     void* templateObj, bool copyTransients, void* instanceGraph,
                                     bool assumeTemplateIsArchetype);

struct FSubstanceElement
{
    UAbsorbedSubstance* Ptr;
    int32 HashNextId;
    int32 HashIndex;
};

namespace
{
struct FSubstanceSet : FTriggeredEffectSet
{
    __forceinline FSubstanceSet()
    {
        Sparse.Elements.Data = 0;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        Sparse.Flags.SecondaryData = 0;
        Sparse.Flags.NumBits = 0;
        Sparse.Flags.MaxBits = 0;
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = 0;
        HashSize = 0;
    }

    __forceinline void Empty()
    {
        Sparse.Elements.Num = 0;
        if (Sparse.Elements.Max)
            ResizeSetElements(&Sparse.Elements, 0);
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Sparse.Flags.NumBits = 0;
        if (Sparse.Flags.MaxBits)
        {
            Sparse.Flags.MaxBits = 0;
            ResizeBitArray(&Sparse.Flags, 0);
        }
        int32 count = HashSize;
        for (int32 i = 0; i < count; ++i)
        {
            int32* secondary = Hash.Secondary;
            int32* base = secondary ? nullptr : &Hash.Inline;
            int32* buckets = (int32*)((uint64)secondary | (uint64)base);
            buckets[i & (HashSize - 1)] = -1;
        }
    }

    __forceinline ~FSubstanceSet()
    {
        Empty();
        HashSize = 0;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        DestroyEffectSetElements(this);
    }
};
}

static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
}

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline uint32* BitWordsMutable(FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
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
    uint32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > flags.NumBits)
        it.CurrentBitIndex = flags.NumBits;
}

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0 << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

struct FSetIterator
{
    const FTriggeredEffectSet* Set;
    FSetBitIterator Bits;
};

static inline FSetIterator MakeIterator(const FTriggeredEffectSet& set, const FSetBitIterator& bits)
{
    FSetIterator it = { &set, bits };
    return it;
}

static inline int32 SetCount(const FTriggeredEffectSet& set)
{
    return set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
}

static __forceinline uint32 HashCombine(uint32 a, uint32 c)
{
    uint32 b = 0x9e3779b9u;
    a += b;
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

static __forceinline void RemoveByKey(FTriggeredEffectSet& set, UAbsorbedSubstance* key)
{
    if (set.Sparse.Elements.Num - set.Sparse.NumFreeIndices != 0)
    {
        int32* secondary = set.Hash.Secondary;
        int64 mask = (int64)set.HashSize - 1;
        int32 h = (int32)HashCombine((uint32)((uint64)key >> 4), 0);
        uint64 hashData = (uint64)secondary;
        int32* buckets = (int32*)(hashData | (-(int64)!hashData & (uint64)&set.Hash.Inline));
        int32 id = buckets[h & mask];
        if (id == -1)
            return;
        FSubstanceElement* data = (FSubstanceElement*)set.Sparse.Elements.Data;
        while (id != -1)
        {
            if (data[id].Ptr == key)
                break;
            id = data[id].HashNextId;
        }
        if (id == -1)
            return;
        FSubstanceElement& element = data[id];
        int32* link = &buckets[(int64)element.HashIndex & mask];
        while (*link != -1)
        {
            if (*link == id)
            {
                *link = element.HashNextId;
                break;
            }
            link = &data[*link].HashNextId;
        }
        uint32 bitMask = _rotl(1u, id);
        if (set.Sparse.NumFreeIndices != 0)
            *(int32*)&((FSubstanceElement*)set.Sparse.Elements.Data)[set.Sparse.FirstFreeIndex] = id;
        FSubstanceElement* freeData = (FSubstanceElement*)set.Sparse.Elements.Data;
        *(int32*)&freeData[id] = -1;
        *((int32*)&freeData[id] + 1) = set.Sparse.NumFreeIndices > 0 ? set.Sparse.FirstFreeIndex : -1;
        ++set.Sparse.NumFreeIndices;
        set.Sparse.FirstFreeIndex = id;
        BitWordsMutable(set.Sparse.Flags)[id / 32] &= ~bitMask;
        return;
    }
}

static __forceinline void AddPointer(TArray<UAbsorbedSubstance*>* arr, UAbsorbedSubstance* const& item)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        Unknown_1402ff420(arr, index);
    arr->Data[index] = item;
}

void sub_14046c3b0(void* self, float value)
{
    uint8* p = (uint8*)self;
    UAbsorbedSubstance* tempCalc = *(UAbsorbedSubstance**)(p + 0x220);
    if (!tempCalc)
    {
        FName tempName;
        FName name = *FNameConstruct(&tempName, L"tempCalcFactors", 1);
        if (*(uint64*)&name == 0)
        {
            NewObjectEmptyNameError(
                self, L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
                      L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
                      L"instead.");
        }
        void* cls = UAbsorbedSubstance_StaticClass();
        tempCalc = (UAbsorbedSubstance*)StaticConstructObject_Internal(cls, self, name, 0, 0, nullptr, false, nullptr, false);
        *(UAbsorbedSubstance**)(p + 0x220) = tempCalc;
    }
    tempCalc->InitFactorHandler();

    if (SetCount(*(FTriggeredEffectSet*)(p + 0x120)) <= 0)
        return;

    float now;
    if (gNextSingleton->worldAssigned == true)
    {
        AWorldTimeAndConditions* wtac = gNextSingleton->WTAC;
        if (wtac && wtac->timeProfileInstance)
            now = wtac->timeProfileInstance->dayFloatResult();
        else
            now = 0.0f;
    }
    else
        now = 0.0f;

    FTriggeredEffectSet& set = *(FTriggeredEffectSet*)(p + 0x120);

    FSubstanceSet toRemove;
    {
        FSetIterator it = MakeIterator(set, MakeBitIterator(set.Sparse.Flags, 0));
        FSetIterator end = MakeIterator(set, MakeBitIterator(set.Sparse.Flags, set.Sparse.Flags.NumBits));
        while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
               it.Bits.Array != end.Bits.Array || it.Set != end.Set)
        {
            UAbsorbedSubstance*& item = ((FSubstanceElement*)it.Set->Sparse.Elements.Data)[it.Bits.CurrentBitIndex].Ptr;
            if (item->stillEffective == true)
            {
                if (((item->calcRateDecomposition + item->calcRateAbsorption + item->calcRateExcretion) / 24.0f + item->takenTime) > now)
                    item->stillEffective = false;
            }
            else
            {
                int32 id;
                AddAbsorbedSubstance(&toRemove, &id, &item, nullptr);
            }
            Advance(it.Bits);
        }
    }

    if (SetCount(toRemove) > 0)
    {
        FSetIterator it = MakeIterator(toRemove, MakeBitIterator(toRemove.Sparse.Flags, 0));
        FSetIterator end = MakeIterator(toRemove, MakeBitIterator(toRemove.Sparse.Flags, toRemove.Sparse.Flags.NumBits));
        while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
               it.Bits.Array != end.Bits.Array || it.Set != end.Set)
        {
            FSubstanceElement& elem = ((FSubstanceElement*)it.Set->Sparse.Elements.Data)[it.Bits.CurrentBitIndex];
            RemoveByKey(set, elem.Ptr);
            AddPointer((TArray<UAbsorbedSubstance*>*)(p + 0x170), elem.Ptr);
            Advance(it.Bits);
        }
    }
}
