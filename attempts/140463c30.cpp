// address: 0x140463c30
// name: Unknown_140463c30
// attempt: 481 of 630 bytes right, 140 of 154 instructions match
// Constructor: empties the arrays and the map, then resets the bounds.
// uses: FMemoryFree = 0x1404ec100
// uses: sub_1404674b0 = 0x1404674b0
// uses: FreeStringIntMap = 0x14029e4d0
#include "core.h"

void FMemoryFree(void* ptr);

struct FArrayData
{
    void* Data;
    int32 Num;
    int32 Max;
    FArrayData() : Data(nullptr), Num(0), Max(0) {}
};

struct FMapElements
{
    void* Data;
    int32 Num;
    int32 Max;
    FMapElements() : Data(nullptr), Num(0), Max(0) {}
};

struct FMapFlags
{
    uint32 InlineBits[4];
    uint32* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    FMapFlags() : SecondaryBits(nullptr), NumBits(0), MaxBits(0) {}
};

struct FMapFreeList
{
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FMapFreeList() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

struct FMapHash
{
    int32 InlineHash;
    void* Hash;
    int32 HashSize;
    FMapHash() : Hash(nullptr), HashSize(0) {}
};

struct FMapData
{
    FMapElements Elements;
    FMapFlags Flags;
    FMapFreeList Free;
    FMapHash HashTable;
};

struct FUnknown_140463c30
{
    FArrayData Names;
    FMapData Map;
    FArrayData ListA;
    FArrayData ListB;
    FArrayData ListC;
    int32 unknown_090;
    uint8 unknown_094;
    double Min[3];
    double Max[3];
    void* unknown_0c8;
    int32 unknown_0d0;
};

void sub_1404674b0(FMapData* to, FMapData* from);
void FreeStringIntMap(void* map, int32 value);

static inline void Clear(FArrayData& a)
{
    a.Data = nullptr;
    a.Num = 0;
    a.Max = 0;
}

static inline void Clear(FMapElements& a)
{
    a.Data = nullptr;
    a.Num = 0;
    a.Max = 0;
}

static inline void MoveArray(FArrayData& to, FArrayData& from)
{
    if (&to != &from)
    {
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
        Clear(from);
    }
}

static inline void DestructItems(FArrayData* items, int32 count)
{
    while (count != 0)
    {
        if (items->Data)
            FMemoryFree(items->Data);
        ++items;
        --count;
    }
}

static inline void MoveNames(FArrayData& to, FArrayData& from)
{
    if (&to != &from)
    {
        DestructItems((FArrayData*)to.Data, to.Num);
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
        Clear(from);
    }
}

static inline void MoveMap(FMapData& to, FMapData& from)
{
    if (&to != &from)
    {
        sub_1404674b0(&to, &from);
        if (!from.HashTable.Hash)
            to.HashTable.InlineHash = from.HashTable.InlineHash;
        if (to.HashTable.Hash)
            FMemoryFree(to.HashTable.Hash);
        to.HashTable.HashSize = from.HashTable.HashSize;
        to.HashTable.Hash = from.HashTable.Hash;
        from.HashTable.Hash = nullptr;
    }
}

static inline void InitMap(FUnknown_140463c30* self)
{
    Clear(self->Map.Elements);
    self->Map.Flags.SecondaryBits = nullptr;
    self->Map.Flags.NumBits = 0;
    self->Map.Flags.MaxBits = 0;
    self->Map.Free.FirstFreeIndex = -1;
    self->Map.Free.NumFreeIndices = 0;
    self->Map.HashTable.Hash = nullptr;
    self->Map.HashTable.HashSize = 0;
}

FUnknown_140463c30* Unknown_140463c30(FUnknown_140463c30* self)
{
    self->Names = FArrayData();
    InitMap(self);
    self->ListA = FArrayData();
    self->ListB = FArrayData();
    self->ListC = FArrayData();

    FArrayData names;
    Clear(names);
    MoveNames(self->Names, names);
    {
        FMapData map = FMapData();
        MoveMap(self->Map, map);
        map.HashTable.HashSize = 0;
        FreeStringIntMap(&map, 0);
        if (map.Flags.SecondaryBits)
            FMemoryFree(map.Flags.SecondaryBits);
        if (map.Elements.Data)
            FMemoryFree(map.Elements.Data);
    }
    FArrayData listA;
    Clear(listA);
    MoveArray(self->ListA, listA);
    FArrayData listB;
    Clear(listB);
    MoveArray(self->ListB, listB);
    FArrayData listC;
    Clear(listC);
    MoveArray(self->ListC, listC);

    self->unknown_090 = 0;
    self->Min[0] = 1000000.0;
    self->Min[1] = 1000000.0;
    self->Min[2] = 1000000.0;
    self->Max[0] = -1000000.0;
    self->Max[1] = -1000000.0;
    self->Max[2] = -1000000.0;
    self->unknown_094 = 0;
    self->unknown_0c8 = nullptr;
    self->unknown_0d0 = 0;
    return self;
}
