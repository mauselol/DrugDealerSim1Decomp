// address: 0x140491930
// name: ASubstancesAndEffects::Tick
// attempt: 297 of 3912 bytes right, 253 of 1006 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14045a650 = 0x14045a650
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: Unknown_140469300 = 0x140469300
// uses: sub_14046b3e0 = 0x14046b3e0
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
void Unknown_1411954d0(void* self);
void FindFirstSetBit(FSetBitIterator* it);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
void DestroyEffectSetElements(void* set);
void sub_140466a60(FTriggeredEffectSet* to, const void* from);
void Unknown_14045a650(FTriggeredEffectSet* set, int32* outId, ATriggeredDrugEffect** value, bool* alreadyInSet);
void Unknown_140469300(FTriggeredEffectSet* set, void* outAlloc);
void Unknown_14048a0a0(FTriggeredEffectSet* set, int32 index, int32 count);
void sub_14046b3e0(AHumanoidActor* actor, float time);
void FMemoryFree(void* ptr);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);

namespace
{
struct FEffectSet : FTriggeredEffectSet
{
    __forceinline FEffectSet()
    {
        Sparse.FirstFreeIndex = -1;
        Sparse.Elements.Data = nullptr;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        Sparse.Flags.SecondaryData = nullptr;
        Sparse.Flags.NumBits = 0;
        Sparse.Flags.MaxBits = 0;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = nullptr;
        HashSize = 0;
    }

    __forceinline ~FEffectSet()
    {
        HashSize = 0;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        DestroyEffectSetElements(this);
    }
};

struct FIntFloatMap
{
    struct FElement
    {
        int32 Key;
        float Value;
        int32 HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;

    __forceinline float* Find(int32 key)
    {
        if (Elements.Num - NumFreeIndices)
        {
            int32* buckets = SecondaryHash ? SecondaryHash : &InlineHash;
            for (int32 id = buckets[key & ((int64)HashSize - 1)]; id != -1;
                 id = Elements.Data[id].HashNextId)
            {
                if (Elements.Data[id].Key == key)
                    return &Elements.Data[id].Value;
            }
        }
        return nullptr;
    }
};

static __forceinline uint32 HashPointer(const void* ptr)
{
    uint32 a = (uint32)((uint64)ptr >> 4);
    uint32 b = (uint32)((uint64)ptr >> 4);
    uint32 c = 0x9e3779b9u;
    a -= c; a ^= (c << 8);
    c -= a; c -= (a >> 13);
    // Jenkins mix
    uint32 h = 0x9e3779b9u;
    uint32 x = (uint32)((uint64)ptr >> 4);
    uint32 y = x;
    h -= x; h ^= (x << 8);
    y = -(int32)(h + x); y ^= (h >> 13);
    x -= h; x -= y; x ^= (y >> 12);
    h -= x; h -= y; h ^= (x << 16);
    y -= h; y -= x; y ^= (h >> 5);
    x -= h; x -= y; x ^= (y >> 3);
    h -= x; h -= y; h ^= (x << 10);
    y -= h; y -= x; y ^= (h >> 15);
    return y;
}

static __forceinline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = (const uint32*)((uint64)flags.SecondaryData | (-(int64)!flags.SecondaryData & (uint64)flags.InlineData));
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

static __forceinline void EmplaceEffect(FEffectSet& set, ATriggeredDrugEffect* eff)
{
    struct { ATriggeredDrugEffect** Ptr; int32 Id; } alloc;
    Unknown_140469300(&set, &alloc);
    if (alloc.Ptr)
    {
        *alloc.Ptr = eff;
        ((int32*)alloc.Ptr)[2] = -1;
    }

    int32 count = set.Sparse.Elements.Num - set.Sparse.NumFreeIndices;
    if (count != 1 && count != 0)
    {
        int32* buckets = set.Hash.Secondary ? set.Hash.Secondary : &set.Hash.Inline;
        uint32 h = HashPointer(*alloc.Ptr);
        int32 existing = buckets[h & ((int64)set.HashSize - 1)];
        FTriggeredEffectElement* elems = static_cast<FTriggeredEffectElement*>(set.Sparse.Elements.Data);
        while (existing != -1)
        {
            if (elems[existing].Effect == *alloc.Ptr)
                break;
            existing = elems[existing].HashNextId;
        }
        if (existing != -1)
        {
            elems[existing].Effect = *alloc.Ptr;
            Unknown_14048a0a0(&set, alloc.Id, 1);
            return;
        }
    }

    int32 desired = 1;
    if ((uint32)count >= 4)
    {
        uint32 n = ((uint32)count >> 1) + 8;
        unsigned long b1, b2;
        _BitScanReverse(&b1, n);
        _BitScanReverse(&b2, n - 1);
        uint32 shift = 32 - (31 - b2);
        if ((31 - b1) != (31 - b2))
            shift = 0;
        desired = 1 << shift;
    }

    if (count > 0 && (set.HashSize == 0 || set.HashSize < desired))
    {
        set.HashSize = desired;
        if (set.Hash.Secondary)
            set.Hash.Secondary = (int32*)FMemory_Realloc(set.Hash.Secondary, 0, 0);
        if (set.HashSize)
        {
            if (set.HashSize > 1)
                set.Hash.Secondary = (int32*)FMemory_Realloc(set.Hash.Secondary, (uint64)set.HashSize * 4, 0);
            else if (set.Hash.Secondary)
                set.Hash.Secondary = (int32*)FMemory_Realloc(set.Hash.Secondary, 0, 0);

            for (int32 i = 0; i < set.HashSize; ++i)
            {
                int32* b = set.Hash.Secondary ? set.Hash.Secondary : &set.Hash.Inline;
                b[i & (set.HashSize - 1)] = -1;
            }

            FSetBitIterator it = MakeBitIterator(set.Sparse.Flags, 0);
            while (it.CurrentBitIndex < set.Sparse.Flags.NumBits)
            {
                int32 curIdx = it.CurrentBitIndex;
                FTriggeredEffectElement* e = static_cast<FTriggeredEffectElement*>(set.Sparse.Elements.Data) + curIdx;
                int32 bucket = (int32)(HashPointer(e->Effect) & (set.HashSize - 1));
                int32* b = set.Hash.Secondary ? set.Hash.Secondary : &set.Hash.Inline;
                e->HashIndex = bucket;
                e->HashNextId = b[bucket];
                b[bucket] = curIdx;
                it.UnvisitedBitMask &= ~it.Mask;
                FindFirstSetBit(&it);
            }
        }
        return;
    }

    int32 bucket = (int32)(HashPointer(*alloc.Ptr) & (set.HashSize - 1));
    int32* b = set.Hash.Secondary ? set.Hash.Secondary : &set.Hash.Inline;
    FTriggeredEffectElement* elems = static_cast<FTriggeredEffectElement*>(set.Sparse.Elements.Data);
    elems[alloc.Id].HashIndex = bucket;
    elems[alloc.Id].HashNextId = b[bucket];
    b[bucket] = alloc.Id;
}
}

void ASubstancesAndEffects::Tick(float DeltaTime)
{
    Unknown_1411954d0(this);
    if (!gNextSingleton)
        return;

    selfTimer += DeltaTime;
    float now = (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        ? gNextSingleton->WTAC->timeProfileInstance->dayFloatResult()
        : 0.0f;

    if (HealthObject)
    {
        float& hTimer = *reinterpret_cast<float*>(reinterpret_cast<uint8*>(HealthObject) + 0x480);
        int32& hFrames = *reinterpret_cast<int32*>(reinterpret_cast<uint8*>(HealthObject) + 0x47c);
        hTimer += DeltaTime;
        ++hFrames;
        if (hTimer > 0.5f)
        {
            sub_14046b3e0(HealthObject, hTimer);
            hTimer = 0.0f;
        }
    }

    for (int32 i = 1; i <= MaxSubstances; ++i)
    {
        FIntFloatMap& concMap = *reinterpret_cast<FIntFloatMap*>(HealthObject->curConcetrations_raw);
        float* foundConc = concMap.Find(i);
        float conc = foundConc ? *foundConc : 0.0f;

        FEffectSet effects;
        GetTriggeredEffectsByIndex(i, effects);
        if (effects.Sparse.Elements.Num - effects.Sparse.NumFreeIndices > 0)
        {
            FEffectSet toTrigger;
            toTrigger.Sparse.Elements.Data = nullptr;
            toTrigger.Sparse.Elements.Num = 0;
            Unknown_14045dca0(&toTrigger.Sparse.Flags, false, 0);
            toTrigger.Sparse.FirstFreeIndex = -1;
            toTrigger.Sparse.NumFreeIndices = 0;
            toTrigger.Hash.Secondary = nullptr;
            toTrigger.HashSize = 0;

            FSetBitIterator it = MakeBitIterator(effects.Sparse.Flags, 0);
            FSetBitIterator endIt = MakeBitIterator(effects.Sparse.Flags, effects.Sparse.Flags.NumBits);
            while (it.CurrentBitIndex != endIt.CurrentBitIndex || it.Array != endIt.Array)
            {
                ATriggeredDrugEffect*& eff = static_cast<FTriggeredEffectElement*>(effects.Sparse.Elements.Data)[it.CurrentBitIndex].Effect;
                if (!eff->rootHandler)
                    eff->rootHandler = this;
                if (*reinterpret_cast<AHumanoidActor**>(reinterpret_cast<uint8*>(eff) + 0x4a8) != HealthObject)
                    *reinterpret_cast<AHumanoidActor**>(reinterpret_cast<uint8*>(eff) + 0x4a8) = HealthObject;

                if (eff->continousEffect == true)
                {
                    if (eff->isWorking == true)
                    {
                        if (conc == 0.0f)
                        {
                            tempSubsBeingAbs = HealthObject->IsSubstanceBeingAbsorbed(i, now);
                            if (!tempSubsBeingAbs || (eff->TimeToLive > 0.0f && eff->TimeToLive <= *reinterpret_cast<float*>(reinterpret_cast<uint8*>(eff) + 0x498)))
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
                             !*reinterpret_cast<uint8*>(reinterpret_cast<uint8*>(eff) + 0x4a4))
                    {
                        int32 id;
                        Unknown_14045a650(&toTrigger, &id, &eff, nullptr);
                    }
                }

                it.UnvisitedBitMask &= ~it.Mask;
                FindFirstSetBit(&it);
            }

            if (toTrigger.Sparse.Elements.Num - toTrigger.Sparse.NumFreeIndices > 0)
                CheckEffectTriggers(toTrigger, i);
        }
    }

    FEffectSet& active = *reinterpret_cast<FEffectSet*>(StdEffectsList_raw);
    if (active.Sparse.Elements.Num - active.Sparse.NumFreeIndices > 0)
    {
        FEffectSet toStart;
        toStart.Sparse.Elements.Data = nullptr;
        toStart.Sparse.Elements.Num = 0;
        Unknown_14045dca0(&toStart.Sparse.Flags, false, 0);
        toStart.Sparse.FirstFreeIndex = -1;
        toStart.Sparse.NumFreeIndices = 0;
        toStart.Hash.Secondary = nullptr;
        toStart.HashSize = 0;

        FSetBitIterator it = MakeBitIterator(active.Sparse.Flags, 0);
        FSetBitIterator endIt = MakeBitIterator(active.Sparse.Flags, active.Sparse.Flags.NumBits);
        while (it.CurrentBitIndex != endIt.CurrentBitIndex || it.Array != endIt.Array)
        {
            ATriggeredDrugEffect* eff = static_cast<FTriggeredEffectElement*>(active.Sparse.Elements.Data)[it.CurrentBitIndex].Effect;
            if (!eff->rootHandler)
                eff->rootHandler = this;
            if (*reinterpret_cast<AHumanoidActor**>(reinterpret_cast<uint8*>(eff) + 0x4a8) != HealthObject)
                *reinterpret_cast<AHumanoidActor**>(reinterpret_cast<uint8*>(eff) + 0x4a8) = HealthObject;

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

            it.UnvisitedBitMask &= ~it.Mask;
            FindFirstSetBit(&it);
        }

        FTriggeredEffectSet copy;
        copy.Sparse.FirstFreeIndex = -1;
        copy.Sparse.Elements.Data = nullptr;
        copy.Sparse.Elements.Num = 0;
        copy.Sparse.Elements.Max = 0;
        copy.Sparse.Flags.SecondaryData = nullptr;
        copy.Sparse.Flags.NumBits = 0;
        copy.Sparse.Flags.MaxBits = 0;
        copy.Sparse.NumFreeIndices = 0;
        copy.Hash.Secondary = nullptr;
        copy.HashSize = 0;
        sub_140466a60(&copy, &toStart);
        ManageLaunchList(copy, now);

        FSetBitIterator it2 = MakeBitIterator(active.Sparse.Flags, 0);
        FSetBitIterator endIt2 = MakeBitIterator(active.Sparse.Flags, active.Sparse.Flags.NumBits);
        while (it2.CurrentBitIndex != endIt2.CurrentBitIndex || it2.Array != endIt2.Array)
        {
            ATriggeredDrugEffect*& eff = static_cast<FTriggeredEffectElement*>(active.Sparse.Elements.Data)[it2.CurrentBitIndex].Effect;
            if (eff->isWorking == true && (eff->continousEffect == true || eff->liveEffect == true))
                DoBasicEffectTick(eff, DeltaTime);

            it2.UnvisitedBitMask &= ~it2.Mask;
            FindFirstSetBit(&it2);
        }
    }
}
