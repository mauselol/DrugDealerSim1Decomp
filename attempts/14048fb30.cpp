// address: 0x14048fb30
// name: Unknown_14048fb30
// attempt: 120 of 993 bytes right, 156 of 266 instructions match
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_1402ff4a0 = 0x1402ff4a0
// uses: Unknown_140398b40 = 0x140398b40
// uses: Unknown_14043d5f0 = 0x14043d5f0
// uses: EmplaceUpgradeIndex = 0x14045b750
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466a60 = 0x140466a60
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

struct FIndexElements
{
    void* Data;
    int32 Num;
    int32 Max;
};

struct FIndexBits
{
    uint32 Inline[4];
    void* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FIndexHash
{
    int32 Inline;
    int32* Secondary;
};

struct FIndexMap
{
    FIndexElements Elements;     // 0x0
    FIndexBits Bits;             // 0x10
    int32 FirstFreeIndex;                   // 0x30
    int32 NumFreeIndices;                   // 0x34
    FIndexHash Hash;             // 0x38
    int32 HashSize;                         // 0x48
};

namespace {
    struct FSetElementId
    {
        int32 Index;
        __forceinline FSetElementId(int32 i) : Index(i) {}
        __forceinline bool IsValidId() const { return Index != -1; }
    };

    template<class Element>
    static __forceinline FSetElementId FindId(FIndexMap& map, int32 key)
    {
        if (map.Elements.Num - map.NumFreeIndices)
        {
            Element* data = (Element*)map.Elements.Data;
            uint64 address = (uint64)map.Hash.Secondary;
            auto hash = (int32*)(address | (-(int64)!address & (uint64)&map.Hash.Inline));
            for (FSetElementId id = hash[(int64)key & ((int64)map.HashSize - 1)];
            id.IsValidId(); id = data[id.Index].HashNextId)
            if (data[id.Index].Key == key) return id;
        }
        return -1;
    }

    template<class Element>
    static __forceinline Element* Find(FIndexMap& map, int32 key)
    {
        FSetElementId id = FindId<Element>(map, key);
        return id.IsValidId() ? (Element*)map.Elements.Data + id.Index : nullptr;
    }
}

struct FIndexEntry { int32 Key, Value, HashNextId, HashIndex; };
struct FIndexPair { const int32* Key; const int32* Value; };
struct FEffectLookup
{
    FIndexMap Outer;
    TArray<FIndexMap> Inner;
    uint8 unknown_60[0x50];
    TArray<FIndexMap> Effects;
};

void ResizeSetElements(void*, int32);
void ResizeBitArray(void*, int32);
void FMemoryFree(void*);
void Unknown_1402ff4a0(TArray<FIndexMap>*, int32);
void Unknown_140398b40(FIndexMap*, const FIndexMap*);
void EmplaceUpgradeIndex(FIndexMap*, int32*, const FIndexPair*, bool*);
void Unknown_14043d5f0(FIndexMap*, int32*, const FIndexPair*, bool*);
void sub_140466a60(void*, const void*);
void DestroyEffectSetElements(void*);

static __forceinline void Init(FIndexMap& set)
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

static __forceinline void Destroy(FIndexMap& set)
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

static __forceinline int32 Append(TArray<FIndexMap>& maps)
{
    uint32 index = maps.Num++;
    if (maps.Num > maps.Max) Unknown_1402ff4a0(&maps, index);
    Init(maps.Data[index]);
    return index;
}

void Unknown_14048fb30(FEffectLookup* lookup, int32 key, int32 type, FIndexMap* effects)
{
    if (!FindId<FIndexEntry>(lookup->Outer, key).IsValidId())
    {
        FIndexMap empty;
        empty = {};
        empty.FirstFreeIndex = -1;
        int32 index = Append(lookup->Inner);
        Unknown_140398b40(&lookup->Inner.Data[index], &empty);
        FIndexPair pair = { &key, &index };
        int32 id;
        EmplaceUpgradeIndex(&lookup->Outer, &id, &pair, nullptr);
        Destroy(empty);
    }
    int32 outerIndex = Find<FIndexEntry>(lookup->Outer, key)->Value;
    auto& inner = lookup->Inner.Data[outerIndex];
    if (!FindId<FIndexEntry>(inner, type).IsValidId())
    {
        int32 index = Append(lookup->Effects);
        sub_140466a60(&lookup->Effects.Data[index], effects);
        FIndexPair pair = { &type, &index };
        int32 id;
        Unknown_14043d5f0(&lookup->Inner.Data[outerIndex], &id, &pair, nullptr);
        sub_140466a60(&lookup->Effects.Data[index], effects);
    }
    else
    {
        int32 index = Find<FIndexEntry>(inner, type)->Value;
        sub_140466a60(&lookup->Effects.Data[index], effects);
    }
    effects->HashSize = 0;
    auto& hashValue = effects->Hash;
    if (hashValue.Secondary) FMemoryFree(effects->Hash.Secondary);
    DestroyEffectSetElements(effects);
}
