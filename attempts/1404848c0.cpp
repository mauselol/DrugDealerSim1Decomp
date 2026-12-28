// address: 0x1404848c0
// name: ABU_UpgradeLineActor::ProcessForLevel
// attempt: 225 of 1850 bytes right, 234 of 510 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: UStaticMeshComponent_StaticClass = 0x1418a2a40
// uses: AActor_GetComponentByClass = 0x141184790
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_UpgradeDetails.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

void FindFirstSetBit(FSetBitIterator* it);
void* UStaticMeshComponent_StaticClass();
void* AActor_GetComponentByClass(void* actor, void* componentClass);

struct FActorSetElement
{
    void* Actor;
    int32 HashNextId;
    int32 HashIndex;
};

struct FActorSet
{
    FSparseElements Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

struct FActorSetIterator
{
    const FActorSet* Set;
    FSetBitIterator Bits;
};

static __forceinline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static __forceinline void SeekSetBit(FSetBitIterator& it)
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
    int32 baseBitIndex = it.BaseBitIndex;
    it.CurrentBitIndex = baseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBeginBitIterator(const FAllocationBits& flags)
{
    FSetBitIterator it;
    it.WordIndex = 0;
    it.Mask = 1u;
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u;
    it.CurrentBitIndex = 0;
    it.BaseBitIndex = 0;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static __forceinline FSetBitIterator MakeEndBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static __forceinline FActorSetIterator MakeBeginIterator(const FActorSet* set)
{
    FActorSetIterator it;
    FSetBitIterator bits = MakeBeginBitIterator(set->Sparse.Flags);
    it.Set = set;
    it.Bits = bits;
    return it;
}

static __forceinline FActorSetIterator MakeEndIterator(const FActorSet* set, int32 start)
{
    FActorSetIterator it;
    FSetBitIterator bits = MakeEndBitIterator(set->Sparse.Flags, start);
    it.Set = set;
    it.Bits = bits;
    return it;
}

static __forceinline bool NotEqual(const FActorSetIterator& a, const FActorSetIterator& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline bool IsA(void* object, void* targetClass)
{
    uint8* objClass = *reinterpret_cast<uint8**>(reinterpret_cast<uint8*>(object) + 0x10);
    uint8* targetBase = reinterpret_cast<uint8*>(targetClass) + 0x88;
    int32 targetDepth = *reinterpret_cast<int32*>(targetBase + 8);
    if (targetDepth > *reinterpret_cast<int32*>(objClass + 0x90))
        return false;
    uint8** bases = *reinterpret_cast<uint8***>(objClass + 0x88);
    return bases[targetDepth] == targetBase;
}

static __forceinline void SetActorHiddenInGame(void* actor, bool bNewHidden)
{
    using Fn = void (*)(void*, bool);
    void** vtable = *reinterpret_cast<void***>(actor);
    reinterpret_cast<Fn>(vtable[0x2c8 / 8])(actor, bNewHidden);
}

static __forceinline void SetMaterial(void* comp, int32 elementIndex, void* material)
{
    using Fn = void (*)(void*, int32, void*);
    void** vtable = *reinterpret_cast<void***>(comp);
    reinterpret_cast<Fn>(vtable[0x508 / 8])(comp, elementIndex, material);
}

void ABU_UpgradeLineActor::ProcessForLevel(int32 procLevel)
{
    if (UpgradesSettings.Num < 1)
        return;

    for (const FBU_ObjectsToDetailsBridge& setting : UpgradesSettings)
    {
        const FActorSet* meshes = reinterpret_cast<const FActorSet*>(setting.TargetStaticMeshes_raw);
        if (meshes->Sparse.Elements.Num - meshes->Sparse.NumFreeIndices < 1)
            continue;
        const FActorSet* detailsSet = reinterpret_cast<const FActorSet*>(setting.UpgradeDetails_raw);
        if (detailsSet->Sparse.Elements.Num - detailsSet->Sparse.NumFreeIndices < 1)
            continue;

        FActorSetIterator dit = MakeBeginIterator(detailsSet);
        FActorSetIterator dend = MakeEndIterator(detailsSet, detailsSet->Sparse.Flags.NumBits);
        for (; NotEqual(dit, dend); dit.Bits.UnvisitedBitMask &= ~dit.Bits.Mask, FindFirstSetBit(&dit.Bits))
        {
            auto ddata = static_cast<const FActorSetElement*>(dit.Set->Sparse.Elements.Data);
            ABU_UpgradeDetails* details = static_cast<ABU_UpgradeDetails*>(ddata[dit.Bits.CurrentBitIndex].Actor);
            if (details->ChangesSet.Num < 1)
                continue;

            for (const FBU_UpgradeDetailsStruct& change : details->ChangesSet)
            {
                if (change.UpgradeLevel != procLevel)
                    continue;

                if (change.DoManipulateExistance == true)
                {
                    FActorSetIterator mit = MakeBeginIterator(meshes);
                    FActorSetIterator mend = MakeEndIterator(meshes, meshes->Sparse.Flags.NumBits);
                    for (; NotEqual(mit, mend); mit.Bits.UnvisitedBitMask &= ~mit.Bits.Mask, FindFirstSetBit(&mit.Bits))
                    {
                        auto mdata = static_cast<const FActorSetElement*>(mit.Set->Sparse.Elements.Data);
                        SetActorHiddenInGame(mdata[mit.Bits.CurrentBitIndex].Actor, !change.UpgradeExistanceTargetState);
                    }
                }
                else if (change.MaterialForSet != nullptr)
                {
                    if (meshes->Sparse.Elements.Num - meshes->Sparse.NumFreeIndices < 1)
                        continue;

                    FActorSetIterator mit = MakeBeginIterator(meshes);
                    FActorSetIterator mend = MakeEndIterator(meshes, meshes->Sparse.Flags.NumBits);
                    for (; NotEqual(mit, mend); mit.Bits.UnvisitedBitMask &= ~mit.Bits.Mask, FindFirstSetBit(&mit.Bits))
                    {
                        auto mdata = static_cast<const FActorSetElement*>(mit.Set->Sparse.Elements.Data);
                        void* const& meshActor = mdata[mit.Bits.CurrentBitIndex].Actor;
                        void* cls = UStaticMeshComponent_StaticClass();
                        void* comp = AActor_GetComponentByClass(meshActor, cls);
                        if (comp && IsA(comp, UStaticMeshComponent_StaticClass()))
                            SetMaterial(comp, change.MaterialSetIndex, change.MaterialForSet);
                    }
                }
            }
        }
    }
}
