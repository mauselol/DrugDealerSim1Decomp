// address: 0x14048bd60
// name: AHumanoidActor::RestoreDataSnapshot
// attempt: 84 of 2363 bytes right, 149 of 582 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: TArrayFloatResize = 0x140328650
// uses: FreeUpgradeIndex = 0x14043dea0
// uses: Unknown_14045abd0 = 0x14045abd0
// uses: EmplaceUpgradeIndex = 0x14045b750
// uses: DestroyEffectSetElements = 0x140465c80
// uses: Unknown_14046b3e0 = 0x14046b3e0
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
// uses: Unknown_140485000 = 0x140485000
// uses: TArrayAddictionMarkResizeTo = 0x14048bce0
// uses: Unknown_14048c6a0 = 0x14048c6a0
// uses: AbsorbedSubstanceComp_StaticClass = 0x14049abb0
// uses: FMemoryFree = 0x1404ec100
// uses: FGuid_NewGuid = 0x1405989c0
// uses: FGuid_ToString = 0x1405a4ae0
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: FMemoryMove = 0x141e3e34a
#include "types/AHumanoidActor.h"
#include "types/UEB_BodyHealth.h"
#include "types/UAddictionComp.h"
#include "types/UAbsorbedSubstanceComp.h"
#include "types/ASubstancesAndEffects.h"
#include "types/FSetBitIterator.h"
#include "types/FTriggeredEffectSet.h"
#include <intrin.h>

struct FGuidData
{
    uint32 A;
    uint32 B;
    uint32 C;
    uint32 D;
};

struct FSubstanceSetElement
{
    UAbsorbedSubstanceComp* Element;
    int32 HashNextId;
    int32 HashIndex;
};

struct FSetHash
{
    int32 Inline;
    int32* Secondary;
};

struct FSet
{
    FSubstanceSetElement* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FSetHash Hash;
    int32 HashSize;
};

struct FIndexElement
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FIndexMap
{
    FIndexElement* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FSetHash Hash;
    int32 HashSize;
};

struct FIndexPair
{
    const int32* Key;
    const int32* Value;
};

struct FSubstanceSetIterator
{
    const FSet* Set;
    FSetBitIterator Bits;
};

struct FIndexMapIterator
{
    const FIndexMap* Map;
    FSetBitIterator Bits;
};

void FindFirstSetBit(FSetBitIterator* it);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void ResizeSetElements(void* elements, int32 newMax);
void TArrayFloatResize(TArray<float>* arr, int32 newNum, int32 prevMax);
void FreeUpgradeIndex(void* map);
void Unknown_14045abd0(FSet* set, int32* outId, const void* element, bool* alreadyInSet);
void EmplaceUpgradeIndex(FIndexMap* map, int32* outId, const FIndexPair* pair, bool* alreadyInSet);
void DestroyEffectSetElements(void* elements);
void Unknown_14046b3e0(AHumanoidActor* self, float deltaTime);
void Unknown_140485000(ASubstancesAndEffects* sae, FTriggeredEffectSet* effects, int32 index);
void TArrayAddictionMarkResizeTo(TArray<FAddictionMark>* arr, int32 newMax);
void Unknown_14048c6a0(UAbsorbedSubstanceComp* comp, TArray<float>* data, int32 startIndex);
void* AbsorbedSubstanceComp_StaticClass();
void FMemoryFree(void* ptr);
FGuidData* FGuid_NewGuid(FGuidData* outGuid);
FString* FGuid_ToString(const FGuidData* guid, FString* outStr, int32 format);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                     uint32 internalFlags, void* templateObj, bool copyTransients,
                                     void* instanceGraph, bool assumeTemplateIsArchetype);
void* FMemoryMove(void* dst, const void* src, uint64 size);

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline int32* GetHashAllocation(FSetHash* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((uint64)hash->Secondary | (inlineMask & (uint64)&hash->Inline));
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

static inline int32* FindInMap(FIndexMap* map, int32 key)
{
    if (map->Num == map->NumFreeIndices)
        return nullptr;
    int32 idx = GetHashAllocation(&map->Hash)[key & (map->HashSize - 1)];
    while (idx != -1)
    {
        FIndexElement& elem = map->Data[idx];
        if (elem.Key == key)
            return &elem.Value;
        idx = elem.HashNextId;
    }
    return nullptr;
}

static inline void ClearSubstanceSet(FSet* set)
{
    set->Num = 0;
    if (set->Max != 0)
        ResizeSetElements(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    set->Flags.NumBits = 0;
    if (set->Flags.MaxBits != 0)
    {
        set->Flags.MaxBits = 0;
        ResizeBitArray(&set->Flags, 0);
    }
    for (int32 i = 0, size = set->HashSize; i < size; ++i)
        GetHashAllocation(&set->Hash)[i & ((int64)set->HashSize - 1)] = -1;
}

static inline void EmptyAddictionArray(TArray<FAddictionMark>& arr)
{
    arr.Num = 0;
    if (arr.Max != 0)
        TArrayAddictionMarkResizeTo(&arr, 0);
}

static inline void CopyFloatArray(TArray<float>& dst, const TArray<float>& src)
{
    dst.Data = nullptr;
    dst.Num = src.Num;
    if (src.Num != 0)
    {
        TArrayFloatResize(&dst, src.Num, 0);
        FMemoryMove(dst.Data, src.Data, (uint64)src.Num * sizeof(float));
    }
    else
    {
        dst.Max = 0;
    }
}

void AHumanoidActor::RestoreDataSnapshot()
{
    UEB_BodyHealth* health = bodyHealth;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;

    FSet* substances = reinterpret_cast<FSet*>(inBodySubstances_raw);
    ClearSubstanceSet(substances);
    EmptyAddictionArray(AddictionData->AddictionData);
    EmptyAddictionArray(ToleranceData->AddictionData);

    if (SaveSpace0.Num >= 9 && SaveSpace0.Data[0] == 1.0f)
    {
        bodyHealth->nervousSystem = SaveSpace0.Data[1];
        bodyHealth->digestiveSystem = SaveSpace0.Data[2];
        bodyHealth->urinaryTract = SaveSpace0.Data[3];
        bodyHealth->liver = SaveSpace0.Data[4];
        bodyHealth->kidneys = SaveSpace0.Data[5];
        bodyHealth->circulatory = SaveSpace0.Data[6];
        bodyHealth->respiratory = SaveSpace0.Data[7];
        bodyHealth->heart = SaveSpace0.Data[8];

        if (SaveSpace3.Num > 0)
        {
            int32 count = static_cast<int32>(SaveSpace3.Data[0]);
            if (count > 0)
            {
                int32 offset = 1;
                for (int32 i = 0; i < count; ++i)
                {
                    FGuidData guid;
                    FGuidData* newGuid = FGuid_NewGuid(&guid);
                    FString guidStr;
                    FGuid_ToString(newGuid, &guidStr, 0);
                    FName tempName;
                    const wchar_t* namePtr = guidStr.Text.Num ? guidStr.Text.Data : L"";
                    FName name = *FNameConstruct(&tempName, namePtr, 1);
                    if (guidStr.Text.Data)
                        FMemoryFree(guidStr.Text.Data);
                    if (*(uint64*)&name == 0)
                    {
                        NewObjectEmptyNameError(
                            this,
                            L"NewObject with empty name can't be used to create default subobjects (inside of UObject "
                            L"derived class constructor) as it produces inconsistent object names. Use "
                            L"ObjectInitializer.CreateDefaultSuobject<> instead.");
                    }
                    void* cls = AbsorbedSubstanceComp_StaticClass();
                    UAbsorbedSubstanceComp* comp = static_cast<UAbsorbedSubstanceComp*>(
                        StaticConstructObject_Internal(cls, this, name, 0, 0, nullptr, false, nullptr, false));

                    TArray<float> saveCopy;
                    CopyFloatArray(saveCopy, SaveSpace3);
                    Unknown_14048c6a0(comp, &saveCopy, offset);
                    comp->drugPointer = SAEptr->GetSubstanceByIndex(comp->substanceIndex);

                    int32 outId;
                    Unknown_14045abd0(substances, &outId, &comp, nullptr);
                    offset += 0x87;
                }
            }
        }
    }

    FIndexMap counts;
    counts.Data = nullptr;
    counts.Num = 0;
    counts.Max = 0;
    counts.Flags.InlineData[0] = 0;
    counts.Flags.InlineData[1] = 0;
    counts.Flags.InlineData[2] = 0;
    counts.Flags.InlineData[3] = 0;
    counts.Flags.SecondaryData = nullptr;
    counts.Flags.NumBits = 0;
    counts.Flags.MaxBits = 0;
    counts.FirstFreeIndex = -1;
    counts.NumFreeIndices = 0;
    counts.Hash.Inline = 0;
    counts.Hash.Secondary = nullptr;
    counts.HashSize = 0;

    if (substances->Num - substances->NumFreeIndices > 0)
    {
        FSubstanceSetIterator it;
        it.Set = substances;
        it.Bits = MakeBitIterator(substances->Flags, 0);
        FSubstanceSetIterator end;
        end.Set = substances;
        end.Bits = MakeBitIterator(substances->Flags, substances->Flags.NumBits);

        for (; !(it.Bits.CurrentBitIndex == end.Bits.CurrentBitIndex &&
                 it.Bits.Array == end.Bits.Array &&
                 it.Set == end.Set);
             it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            UAbsorbedSubstanceComp* comp = it.Set->Data[it.Bits.CurrentBitIndex].Element;
            if (comp->stillEffective == true)
            {
                if (!FindInMap(&counts, comp->substanceIndex))
                {
                    int32 zero = 0;
                    FIndexPair pair;
                    pair.Key = &comp->substanceIndex;
                    pair.Value = &zero;
                    int32 outId;
                    EmplaceUpgradeIndex(&counts, &outId, &pair, nullptr);
                }
                int32* countPtr = FindInMap(&counts, comp->substanceIndex);
                ++(*countPtr);
            }
        }
    }

    Unknown_14046b3e0(this, 0.0f);

    if (counts.Num - counts.NumFreeIndices > 0)
    {
        FIndexMapIterator it;
        it.Map = &counts;
        it.Bits = MakeBitIterator(counts.Flags, 0);
        FIndexMapIterator end;
        end.Map = &counts;
        end.Bits = MakeBitIterator(counts.Flags, counts.Flags.NumBits);

        for (; !(it.Bits.CurrentBitIndex == end.Bits.CurrentBitIndex &&
                 it.Bits.Array == end.Bits.Array &&
                 it.Map == end.Map);
             it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            int32 substanceIdx = it.Map->Data[it.Bits.CurrentBitIndex].Key;
            FTriggeredEffectSet effects;
            effects.Sparse.Elements.Data = nullptr;
            effects.Sparse.Elements.Num = 0;
            effects.Sparse.Elements.Max = 0;
            effects.Sparse.Flags.SecondaryData = nullptr;
            effects.Sparse.Flags.NumBits = 0;
            effects.Sparse.Flags.MaxBits = 0;
            effects.Sparse.FirstFreeIndex = -1;
            effects.Sparse.NumFreeIndices = 0;
            effects.Hash.Secondary = nullptr;
            effects.HashSize = 0;
            SAEptr->GetTriggeredEffectsByIndex(substanceIdx, effects);
            Unknown_140485000(SAEptr, &effects, substanceIdx);
            effects.HashSize = 0;
            if (effects.Hash.Secondary)
                FMemoryFree(effects.Hash.Secondary);
            DestroyEffectSetElements(&effects);
        }
    }

    counts.HashSize = 0;
    if (counts.Hash.Secondary)
        FMemoryFree(counts.Hash.Secondary);
    FreeUpgradeIndex(&counts);
}
