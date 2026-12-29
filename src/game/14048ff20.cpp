// address: 0x14048ff20
// name: Unknown_14048ff20
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_14027e480 = 0x14027e480
// uses: Unknown_1402ff4a0 = 0x1402ff4a0
// uses: Unknown_140398b40 = 0x140398b40
// uses: Unknown_14043d5f0 = 0x14043d5f0
// uses: EmplaceUpgradeIndex = 0x14045b750
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void ResizeSetElements(void* elements, int32 num);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);

namespace {
struct FElementArray
{
    void* Data;
    int32 Num;
    int32 Max;
    __forceinline FElementArray() : Data(0), Num(0), Max(0) {}
};

struct FIndexBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
    __forceinline FIndexBits() : Secondary(0), NumBits(0), MaxBits(0) {}
};

struct FHashStorage
{
    int32 Inline;
    int32* Secondary;
    __forceinline FHashStorage() : Secondary(0) {}
};

// Value-initializing this gives the zeroing the game does for its temporary map.
struct FEmptyIndexMap
{
    FElementArray Elements;
    FIndexBits Bits;
    int32 FirstFreeIndex = -1;
    int32 NumFreeIndices = 0;
    FHashStorage Hash;
    int32 HashSize = 0;
};
}

// The declarations of 0x1404718e0, so both files name the same types.
struct FIndexElement
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FIndexHash
{
    int32 Inline;
    int32* Secondary;
};

struct FIndexMap
{
    FIndexElement* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FIndexHash Hash;
    int32 HashSize;
};

struct FIndexPair
{
    const int32* Key;
    const int32* Value;
};

// Same layout as the class of 0x140477a40: a flag for each pair of keys.
struct FFlagLookup
{
    FIndexMap rows;                                             // 0x0
    TArray<FIndexMap> columns;                                  // 0x50
    uint8 unknown_60[0x50];
    TArray<bool> values;                                        // 0xb0
};

void Unknown_1402ff4a0(void* array, int32 prevNum);        // grows an array of 0x50-byte sets
void Unknown_140398b40(FIndexMap* to, const FIndexMap* from);
void EmplaceUpgradeIndex(FIndexMap* map, int32* outId, const FIndexPair* pair, bool* alreadyInSet);
void Unknown_14043d5f0(FIndexMap* map, int32* outId, const FIndexPair* pair, bool* alreadyInSet);
void Unknown_14027e480(void* array, int32 prevNum);        // grows an array of bytes

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

static __forceinline int32* GetAllocation(FIndexHash& hash)
{
    uint64 address = (uint64)hash.Secondary;
    return (int32*)(address | (-(int64)!address & (uint64)&hash.Inline));
}

static __forceinline FSetElementId FindId(FIndexMap& map, int32 key)
{
    if (map.Num - map.NumFreeIndices)
    {
        for (FSetElementId id = GetAllocation(map.Hash)[key & ((int64)map.HashSize - 1)]; id.IsValidId();
             id = map.Data[id.Index].HashNextId)
            if (map.Data[id.Index].Key == key)
                return id;
    }
    return FSetElementId(-1);
}

static __forceinline FIndexElement* Find(FIndexMap& map, int32 key)
{
    FSetElementId id = FindId(map, key);
    return id.IsValidId() ? map.Data + id.Index : 0;
}

static __forceinline void Destroy(FEmptyIndexMap& set)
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
        ResizeBitArray((FAllocationBits*)&set.Bits, 0);
    }
    if (set.Bits.Secondary)
        FMemoryFree(set.Bits.Secondary);
    if (set.Elements.Data)
        FMemoryFree(set.Elements.Data);
}

static __forceinline void Init(FIndexMap& map)
{
    map.Data = 0;
    map.Num = 0;
    map.Max = 0;
    map.Flags.SecondaryData = 0;
    map.Flags.NumBits = 0;
    map.Flags.MaxBits = 0;
    map.FirstFreeIndex = -1;
    map.NumFreeIndices = 0;
    map.Hash.Secondary = 0;
    map.HashSize = 0;
}

static __forceinline int32 AddMap(TArray<FIndexMap>& maps, const FEmptyIndexMap& map)
{
    int32 index = maps.Num++;
    if (maps.Num > maps.Max)
        Unknown_1402ff4a0(&maps, index);
    FIndexMap* element = maps.Data + index;
    Init(*element);
    Unknown_140398b40(element, reinterpret_cast<const FIndexMap*>(&map));
    return index;
}

static __forceinline int32 AddValue(TArray<bool>& values, bool value)
{
    int32 index = values.Num++;
    if (values.Num > values.Max)
        Unknown_14027e480(&values, index);
    values.Data[index] = value;
    return index;
}

void Unknown_14048ff20(FFlagLookup* lookup, int32 first, int32 second, bool value)
{
    if (!FindId(lookup->rows, first).IsValidId())
    {
        FEmptyIndexMap empty = FEmptyIndexMap();
        int32 index = AddMap(lookup->columns, empty);
        FIndexPair pair = { &first, &index };
        int32 id;
        EmplaceUpgradeIndex(&lookup->rows, &id, &pair, 0);
        Destroy(empty);
    }
    int32 row = Find(lookup->rows, first)->Value;
    if (!FindId(lookup->columns.Data[row], second).IsValidId())
    {
        int32 index = AddValue(lookup->values, value);
        FIndexPair pair = { &second, &index };
        int32 id;
        Unknown_14043d5f0(&lookup->columns.Data[row], &id, &pair, 0);
        // NOTE: the game stores the value a second time after adding it.
        lookup->values.Data[index] = value;
    }
    else
    {
        lookup->values.Data[Find(lookup->columns.Data[row], second)->Value] = value;
    }
}
