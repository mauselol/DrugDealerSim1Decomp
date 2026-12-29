// address: 0x140491930
// name: ASubstancesAndEffects::Tick
// attempt: 3862 of 3912 bytes right, 995 of 1006 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14045a650 = 0x14045a650
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: Unknown_140469300 = 0x140469300
// uses: AHumanoidActor::CalcSubstanceFactors = 0x14046b3e0
// uses: ATriggeredDrugEffect::CheckTrigger = 0x14046e7c0
// uses: ASubstancesAndEffects::DoBasicEffectTick = 0x140474540
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
// uses: AHumanoidActor::IsSubstanceBeingAbsorbed = 0x14047d650
// uses: ASubstancesAndEffects::ManageLaunchList = 0x14047e3c0
// uses: ASubstancesAndEffects::CheckEffectTriggers = 0x140485000
// uses: ATriggeredDrugEffect::PureEffectEnd = 0x140485510
// uses: Unknown_14048a0a0 = 0x14048a0a0
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Realloc = 0x1404f8bd0
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: gNextSingleton = 0x142dab208
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/AHumanoidActor.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include <intrin.h>

extern UNextSingleton* gNextSingleton;
void Unknown_1411954d0(void* self, float deltaTime);
void FindFirstSetBit(FSetBitIterator* it);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
void DestroyEffectSetElements(void* set);
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from);
void Unknown_14045a650(FTriggeredEffectSet* set, int32* outId, ATriggeredDrugEffect* const* value, bool* alreadyInSet);
struct FFreeSlot16
{
    int32 PrevFreeIndex;
    int32 NextFreeIndex;
    uint8 unknown_8[0x8];
};

static_assert(sizeof(FFreeSlot16) == 16);

using FFreeListStorage = TSparseStorage<FFreeSlot16>;

struct FAllocationInfo
{
    int32 Index;
    FFreeSlot16* Pointer;
};
struct FSparseArray16;
FAllocationInfo* Unknown_140469300(FFreeListStorage* self, FAllocationInfo* result);
void Unknown_14048a0a0(FSparseArray16* array, int32 index, int32 count);
void FMemoryFree(void* ptr);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

struct FOwnedEffectSet : FTriggeredEffectSet
{
    __forceinline FOwnedEffectSet(bool initFlags = true)
    {
        Sparse.Elements.Data = nullptr;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        if (initFlags)
            Unknown_14045dca0(&Sparse.Flags, false, 0);
        else
        {
            Sparse.Flags.SecondaryData = nullptr;
            Sparse.Flags.MaxBits = 0;
            Sparse.Flags.NumBits = 0;
        }
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = nullptr;
        HashSize = 0;
    }

    __forceinline FOwnedEffectSet(const FOwnedEffectSet& value) : FOwnedEffectSet(false)
    {
        sub_140466a60(this, &value);
    }

    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        DestroyEffectSetElements(this);
    }
};

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() : Index(-1) {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct ConcentrationElement
{
    struct
    {
        int32 Key;
        float Value;
    } Pair;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHash
{
    FSetElementId Inline[2];
    FSetElementId* Secondary;
    // Unreal's inline allocator: the heap pointer if there is one, else the inline buckets.
    __forceinline FSetElementId* GetAllocation() const
    {
        const uint64 a = reinterpret_cast<uint64>(Secondary);
        return reinterpret_cast<FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(Inline)));
    }
};

struct ConcentrationMap
{
    TArray<ConcentrationElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex, NumFreeIndices;
    FHash Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(int32 key) const
    {
        if (Elements.Num - NumFreeIndices)
            for (FSetElementId id = Hash.GetAllocation()[key & (HashSize - 1)]; id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
                if (Elements.Data[id.Index].Pair.Key == key) return id;
        return FSetElementId(-1);
    }
    __forceinline const ConcentrationElement* Find(int32 key) const
    {
        FSetElementId id = FindId(key);
        if (id.IsValidId()) return &Elements.Data[id.Index];
        return 0;
    }
    __forceinline bool Contains(int32 key) const { return FindId(key).IsValidId(); }
    __forceinline float operator[](int32 key) const { return Find(key)->Pair.Value; }
};

}

static inline void Mix(uint32& value, uint32 x, uint32 y, uint32 shifted)
{
    value -= x;
    value -= y;
    value ^= shifted;
}

static __forceinline uint32 HashCombine(uint32 a, uint32 c)
{
    uint32 b = 0x9e3779b9u;
    a += 0x9e3779b9;
    Mix(a, b, c, c >> 13);
    Mix(b, c, a, a << 8);
    Mix(c, a, b, b >> 13);
    Mix(a, b, c, c >> 12);
    Mix(b, c, a, a << 16);
    Mix(c, a, b, b >> 5);
    Mix(a, b, c, c >> 3);
    Mix(b, c, a, a << 10);
    Mix(c, a, b, b >> 15);
    return c;
}

static inline uint32 GetTypeHash(const void* key)
{
    return HashCombine((uint32)((uint64)key >> 4), 0);
}

static inline uint32 CountLeadingZeros(uint32 value)
{
    unsigned long index;
    if (!_BitScanReverse(&index, value))
        return 32;
    return 31 - index;
}

static inline uint32 CeilLogTwo(uint32 value)
{
    int32 bitmask = (int32)(CountLeadingZeros(value) << 26) >> 31;
    return (32 - CountLeadingZeros(value - 1)) & ~bitmask;
}

static inline uint32 RoundUpToPowerOfTwo(uint32 value)
{
    return 1 << CeilLogTwo(value);
}

struct FEffectSetIterator
{
    FTriggeredEffectSet* Set;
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
    int32 num = flags.NumBits;
    const uint32* words = BitWords(flags);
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

static __forceinline FEffectSetIterator begin(FTriggeredEffectSet& set)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, 0);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline FEffectSetIterator CreateIterator(FTriggeredEffectSet& set, int32 start)
{
    FSetBitIterator bits;
    bits.WordIndex = start >> 5;
    bits.Mask = 1u << (start & 31);
    bits.Array = &set.Sparse.Flags;
    bits.UnvisitedBitMask = ~0u << (start & 31);
    bits.CurrentBitIndex = start;
    bits.BaseBitIndex = start & ~31;
    if (bits.CurrentBitIndex != bits.Array->NumBits)
        FindFirstSetBit(&bits);
    return {&set, bits};
}

static __forceinline FEffectSetIterator end(FTriggeredEffectSet& set)
{
    FEffectSetIterator it;
    FSetBitIterator bits = MakeBitIterator(set.Sparse.Flags, set.Sparse.Flags.NumBits);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

static __forceinline bool operator!=(const FEffectSetIterator& a, const FEffectSetIterator& b)
{
    int32 currentBitIndex = a.Bits.CurrentBitIndex;
    return !(currentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline void operator++(FEffectSetIterator& it)
{
    it.Bits.UnvisitedBitMask &= ~it.Bits.Mask;
    FindFirstSetBit(&it.Bits);
}

static __forceinline ATriggeredDrugEffect*& operator*(const FEffectSetIterator& it)
{
    auto data = static_cast<FTriggeredEffectElement*>(it.Set->Sparse.Elements.Data);
    return data[it.Bits.CurrentBitIndex].Effect;
}

static __forceinline int32 Count(FTriggeredEffectSet& set)
{
    return set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
}

static __forceinline int32& GetTypedHash(FTriggeredEffectSet& set, int32 index)
{
    uint64 inlineMask = 0ull - (set.Hash.Secondary == nullptr);
    int32* buckets = (int32*)((uint64)set.Hash.Secondary | (inlineMask & (uint64)&set.Hash.Inline));
    return buckets[index & (set.HashSize - 1)];
}

static __forceinline void HashElement(FTriggeredEffectSet& set, int32 id, FTriggeredEffectElement& element)
{
    element.HashIndex = GetTypeHash(element.Effect) & (set.HashSize - 1);
    element.HashNextId = GetTypedHash(set, element.HashIndex);
    GetTypedHash(set, element.HashIndex) = id;
}

static __forceinline void ResizeHeap(int32*& heap, int32 size)
{
    if (heap || size)
        heap = (int32*)FMemory_Realloc(heap, (uint64)size * sizeof(int32), 0);
}

// Rehash always discards the old buckets, so there are no elements to relocate.
static __forceinline void ResizeHash(FSetHashBuckets& hash, int32 size)
{
    if ((uint32)size <= 1)
    {
        if (hash.Secondary)
            ResizeHeap(hash.Secondary, 0);
    }
    else if (!hash.Secondary)
        hash.Secondary = (int32*)FMemory_Realloc(nullptr, (uint64)size * sizeof(int32), 0);
    else
        ResizeHeap(hash.Secondary, size);
}

static __forceinline void Rehash(FTriggeredEffectSet& set)
{
    ResizeHash(set.Hash, 0);
    int32 size = set.HashSize;
    if (size)
    {
        ResizeHash(set.Hash, size);
        for (int32 i = 0; i < size; ++i)
            GetTypedHash(set, i) = -1;

        FEffectSetIterator it;
        it.Bits = MakeBitIterator(set.Sparse.Flags, 0);
        it.Set = &set;
        while (it.Bits.CurrentBitIndex < it.Bits.Array->NumBits)
        {
            int32 id = it.Bits.CurrentBitIndex;
            auto elements = static_cast<FTriggeredEffectElement*>(it.Set->Sparse.Elements.Data);
            HashElement(set, id, elements[id]);
            ++it;
        }
    }
}

static __forceinline FSetElementId FindId(FTriggeredEffectSet& set, ATriggeredDrugEffect* key)
{
    if (Count(set))
    {
        auto elements = static_cast<FTriggeredEffectElement*>(set.Sparse.Elements.Data);
        for (FSetElementId id = GetTypedHash(set, GetTypeHash(key)); id.IsValidId(); id = elements[id.Index].HashNextId)
            if (elements[id.Index].Effect == key)
                return id;
    }
    return FSetElementId();
}

static __forceinline FTriggeredEffectElement* ConstructElement(const FAllocationInfo& allocation, ATriggeredDrugEffect* const& eff)
{
    if (allocation.Pointer)
    {
        auto element = reinterpret_cast<FTriggeredEffectElement*>(allocation.Pointer);
        element->Effect = eff;
        element->HashNextId = -1;
        return element;
    }
    return nullptr;
}

static __forceinline bool ConditionalRehash(FTriggeredEffectSet& set, int32 count)
{
    int32 desired = (uint32)count >= 4 ? RoundUpToPowerOfTwo((uint32)count / 2 + 8) : 1;
    if (count > 0 && (!set.HashSize || set.HashSize < desired))
    {
        set.HashSize = desired;
        Rehash(set);
        return true;
    }
    return false;
}

static __forceinline FSetElementId EmplaceEffect(FTriggeredEffectSet& set, ATriggeredDrugEffect* const& eff)
{
    FAllocationInfo allocation;
    Unknown_140469300(reinterpret_cast<FFreeListStorage*>(&set.Sparse), &allocation);
    FSetElementId id(allocation.Index);
    auto element = ConstructElement(allocation, eff);

    bool alreadyInSet = false;
    if (Count(set) != 1)
    {
        FSetElementId existing = FindId(set, element->Effect);
        alreadyInSet = existing.IsValidId();
        if (alreadyInSet)
        {
            auto elements = static_cast<FTriggeredEffectElement*>(set.Sparse.Elements.Data);
            elements[existing.Index].Effect = element->Effect;
            Unknown_14048a0a0(reinterpret_cast<FSparseArray16*>(&set.Sparse), id.Index, 1);
            id = existing;
        }
    }
    if (!alreadyInSet)
    {
        if (!ConditionalRehash(set, Count(set)))
            HashElement(set, id.Index, *element);
    }
    return id;
}

static __forceinline FTriggeredEffectSet& AsSet(uint8* raw)
{
    return *reinterpret_cast<FTriggeredEffectSet*>(raw);
}

void ASubstancesAndEffects::Tick(float DeltaTime)
{
    Unknown_1411954d0(this, DeltaTime);
    if (!gNextSingleton)
        return;

    selfTimer += DeltaTime;
    float now = (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        ? gNextSingleton->WTAC->timeProfileInstance->dayFloatResult()
        : 0.0f;

    if (HealthObject)
    {
        HealthObject->unknown_480 += DeltaTime;
        ++HealthObject->unknown_47c;
        if (HealthObject->unknown_480 > 0.5f)
        {
            HealthObject->CalcSubstanceFactors(HealthObject->unknown_480);
            HealthObject->unknown_480 = 0.0f;
        }
    }

    for (int32 i = 1; i <= MaxSubstances; ++i)
    {
        float conc = reinterpret_cast<const ConcentrationMap*>(HealthObject->curConcetrations_raw)->Contains(i)
            ? (*reinterpret_cast<const ConcentrationMap*>(HealthObject->curConcetrations_raw))[i] : 0.0f;

        FOwnedEffectSet effects(false);
        GetTriggeredEffectsByIndex(i, effects);
        if (Count(effects) > 0)
        {
            FOwnedEffectSet toTrigger;
            for (ATriggeredDrugEffect*& eff : effects)
            {
                if (!eff->rootHandler)
                    eff->rootHandler = this;
                if (eff->HealthObject != HealthObject)
                    eff->HealthObject = HealthObject;

                if (eff->continousEffect == true)
                {
                    if (eff->isWorking == true)
                    {
                        if (conc == 0.0f)
                        {
                            tempSubsBeingAbs = HealthObject->IsSubstanceBeingAbsorbed(i, now);
                            if (!tempSubsBeingAbs || (eff->TimeToLive > 0.0f && eff->TimeToLive <= eff->InnerEffectTimer))
                                eff->PureEffectEnd();
                        }
                        else if (!eff->CheckTrigger(HealthObject, now))
                        {
                            eff->PureEffectEnd();
                        }
                        else
                        {
                            DoBasicEffectTick(eff, DeltaTime);
                        }
                    }
                    else if (!eff->isWorking && HealthObject->IsSubstanceBeingAbsorbed(i, now) == true &&
                             !eff->DrugSessionRun)
                    {
                        int32 id;
                        Unknown_14045a650(&toTrigger, &id, &eff, nullptr);
                    }
                }
            }

            if (Count(toTrigger) > 0)
                CheckEffectTriggers(toTrigger, i);
        }
    }

    if (Count(AsSet(StdEffectsList_raw)) > 0)
    {
        FOwnedEffectSet toStart;
        auto& active = AsSet(StdEffectsList_raw);
        for (auto it = CreateIterator(active, 0), last = CreateIterator(active, active.Sparse.Flags.NumBits); it != last; ++it)
        {
            ATriggeredDrugEffect*& eff = *it;
            if (!eff->rootHandler)
                eff->rootHandler = this;
            if (eff->HealthObject != HealthObject)
                eff->HealthObject = HealthObject;

            bool triggered = eff->CheckTrigger(HealthObject, now);
            if (!eff->isWorking)
            {
                if (triggered == true || eff->liveEffect == true)
                    EmplaceEffect(toStart, eff);
            }
            else if (!eff->liveEffect && !triggered)
            {
                eff->PureEffectEnd();
            }
        }

        ManageLaunchList(toStart, now);

        for (ATriggeredDrugEffect*& eff : AsSet(StdEffectsList_raw))
        {
            if (eff->isWorking == true && (eff->continousEffect == true || eff->liveEffect == true))
                DoBasicEffectTick(eff, DeltaTime);
        }
    }
}
