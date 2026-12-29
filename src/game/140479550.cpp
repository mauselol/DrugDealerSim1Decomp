// address: 0x140479550
// name: Unknown_140479550Class::Unknown_140479550
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
#include "core.h"
#include "types/FTriggeredEffectSet.h"

FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from);
void FMemoryFree(void* ptr);
void DestroyEffectSetElements(void* set);

// The by-value sparse map layout from FTriggeredEffectSet.
struct FOwnedEffectSet : FTriggeredEffectSet
{
    __forceinline FOwnedEffectSet()
    {
        Sparse.Elements.Data = 0;
        Sparse.Elements.Num = 0;
        Sparse.Elements.Max = 0;
        // NOTE: plain field stores let the compiler move FirstFreeIndex before the zero stores.
        uint64* flagsTail = reinterpret_cast<uint64*>(&Sparse.Flags.SecondaryData);
        flagsTail[0] = 0;
        flagsTail[1] = 0;
        Sparse.FirstFreeIndex = -1;
        Sparse.NumFreeIndices = 0;
        Hash.Secondary = 0;
        HashSize = 0;
    }

    __forceinline FOwnedEffectSet(FOwnedEffectSet&& fallback) : FOwnedEffectSet()
    {
        sub_140467110(Sparse, fallback.Sparse);
        if (!fallback.Hash.Secondary)
            Hash.Inline = fallback.Hash.Inline;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        Hash.Secondary = fallback.Hash.Secondary;
        int32*& sourceHash = fallback.Hash.Secondary;
        sourceHash = 0;
        HashSize = fallback.HashSize;
    }

    __forceinline FOwnedEffectSet(const FOwnedEffectSet& value) : FOwnedEffectSet()
    {
        sub_140466a60(this, &value);
    }

    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        int32*& allocation = Hash.Secondary;
        if (allocation)
            FMemoryFree(allocation);
        DestroyEffectSetElements(this);
    }
};

struct Unknown_14047b1a0Class
{
    bool Unknown_14047b1a0(int32 first, int32 second);
    FOwnedEffectSet Unknown_1404778a0(int32 first, int32 second, FOwnedEffectSet fallback);
};

struct Unknown_140479550Class
{
    uint8 unknown_00[0x30];
    Unknown_14047b1a0Class* inner;

    FOwnedEffectSet Unknown_140479550(int32 index);
};

FOwnedEffectSet Unknown_140479550Class::Unknown_140479550(int32 index)
{
    Unknown_14047b1a0Class* map = inner;
    if (map->Unknown_14047b1a0(index, 10))
        return map->Unknown_1404778a0(index, 10, FOwnedEffectSet());
    return FOwnedEffectSet();
}
