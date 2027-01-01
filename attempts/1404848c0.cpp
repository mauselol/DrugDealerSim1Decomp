// address: 0x1404848c0
// name: ABU_UpgradeLineActor::ProcessForLevel
// attempt: 284 of 1850 bytes right, 296 of 510 instructions match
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

template <typename T>
struct TSetView
{
    struct FElement
    {
        T Value;
        int32 HashNextId;
        int32 HashIndex;
    };

    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    uint8 Hash[0x18];
};

template <typename T>
struct TSetIterator
{
    const TSetView<T>* Set;
    FSetBitIterator Bits;
};

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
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
    uint32 cleared = remaining & (remaining - 1);
    it.Mask = cleared ^ remaining;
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
    if (it.CurrentBitIndex == it.Array->NumBits)
        return it;
    SeekSetBit(it);
    return it;
}

template <typename T>
static __forceinline TSetIterator<T> MakeSetIterator(const TSetView<T>& set, int32 start)
{
    TSetIterator<T> it;
    FSetBitIterator bits = MakeBitIterator(set.AllocationFlags, start);
    it.Set = &set;
    it.Bits = bits;
    return it;
}

template <typename T>
static inline bool NotEqual(const TSetIterator<T>& a, const TSetIterator<T>& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

struct FClassBaseChain
{
    FClassBaseChain** Bases;
    int32 Depth;
};

// The class test compares addresses of this base part, without a null check.
struct FClassFields
{
    uint8 unknown_000[0x88];
};

class UClass : public FClassFields, public FClassBaseChain
{
};

struct UObject
{
    void* VTable;
    int32 ObjectFlags;
    int32 TableIndex;
    UClass* Class;
};

static inline bool HasBase(const FClassBaseChain& own, const FClassBaseChain& wanted)
{
    return wanted.Depth <= own.Depth && own.Bases[wanted.Depth] == &wanted;
}

static inline bool IsA(const UObject* object, const UClass* type)
{
    const UClass* ownClass = object->Class;
    // Unreal's own IsA states here that both classes exist, so that no null checks are made for the base part.
    __assume(type);
    __assume(ownClass);
    return HasBase(*ownClass, *type);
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
        const TSetView<void*>& meshes = *(const TSetView<void*>*)setting.TargetStaticMeshes_raw;
        if (meshes.Elements.Num - meshes.NumFreeIndices < 1)
            continue;

        const TSetView<ABU_UpgradeDetails*>& detailsSet = *(const TSetView<ABU_UpgradeDetails*>*)setting.UpgradeDetails_raw;
        if (detailsSet.Elements.Num - detailsSet.NumFreeIndices < 1)
            continue;

        TSetIterator<ABU_UpgradeDetails*> it = MakeSetIterator(detailsSet, 0);
        TSetIterator<ABU_UpgradeDetails*> end = MakeSetIterator(detailsSet, detailsSet.AllocationFlags.NumBits);
        for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
        {
            ABU_UpgradeDetails* details = it.Set->Elements.Data[it.Bits.CurrentBitIndex].Value;
            if (details->ChangesSet.Num < 1)
                continue;

            for (const FBU_UpgradeDetailsStruct& change : details->ChangesSet)
            {
                if (change.UpgradeLevel != procLevel)
                    continue;

                if (change.DoManipulateExistance == true)
                {
                    TSetIterator<void*> mit = MakeSetIterator(meshes, 0);
                    TSetIterator<void*> mend = MakeSetIterator(meshes, meshes.AllocationFlags.NumBits);
                    for (; NotEqual(mit, mend); mit.Bits.UnvisitedBitMask &= ~mit.Bits.Mask, FindFirstSetBit(&mit.Bits))
                    {
                        SetActorHiddenInGame(mit.Set->Elements.Data[mit.Bits.CurrentBitIndex].Value, !change.UpgradeExistanceTargetState);
                    }
                }
                else if (change.MaterialForSet != nullptr)
                {
                    if (meshes.Elements.Num - meshes.NumFreeIndices < 1)
                        continue;

                    TSetIterator<void*> mit = MakeSetIterator(meshes, 0);
                    TSetIterator<void*> mend = MakeSetIterator(meshes, meshes.AllocationFlags.NumBits);
                    for (; NotEqual(mit, mend); mit.Bits.UnvisitedBitMask &= ~mit.Bits.Mask, FindFirstSetBit(&mit.Bits))
                    {
                        void* meshActor = mit.Set->Elements.Data[mit.Bits.CurrentBitIndex].Value;
                        void* cls = UStaticMeshComponent_StaticClass();
                        void* comp = AActor_GetComponentByClass(meshActor, cls);
                        if (comp && IsA((const UObject*)comp, (const UClass*)UStaticMeshComponent_StaticClass()))
                            SetMaterial(comp, change.MaterialSetIndex, change.MaterialForSet);
                    }
                }
            }
        }
    }
}
