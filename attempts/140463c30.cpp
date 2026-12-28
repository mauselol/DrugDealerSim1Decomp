// address: 0x140463c30
// name: Unknown_140463c30
// attempt: 86 of 630 bytes right, 102 of 154 instructions match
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
};

struct FMapData
{
    FArrayData Elements;
    uint32 InlineBits[4];
    uint32* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    void* Hash;
    int32 HashSize;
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
void FreeStringIntMap(FMapData* map, int32 value);

static inline void Clear(FArrayData& a)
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

static inline void MoveNames(FArrayData& to, FArrayData& from)
{
    if (&to != &from)
    {
        FArrayData* item = (FArrayData*)to.Data;
        for (int32 count = to.Num; count != 0; --count, ++item)
        {
            if (item->Data)
                FMemoryFree(item->Data);
        }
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
        if (!from.Hash)
            to.InlineHash = from.InlineHash;
        if (to.Hash)
            FMemoryFree(to.Hash);
        to.Hash = from.Hash;
        to.HashSize = from.HashSize;
        from.Hash = nullptr;
        from.HashSize = 0;
    }
}

static inline void Init(FMapData& map)
{
    Clear(map.Elements);
    map.InlineBits[0] = 0;
    map.InlineBits[1] = 0;
    map.InlineBits[2] = 0;
    map.InlineBits[3] = 0;
    map.SecondaryBits = nullptr;
    map.NumBits = 0;
    map.MaxBits = 0;
    map.FirstFreeIndex = -1;
    map.NumFreeIndices = 0;
    map.Hash = nullptr;
    map.HashSize = 0;
}

FUnknown_140463c30* Unknown_140463c30(FUnknown_140463c30* self)
{
    Clear(self->Names);
    Init(self->Map);
    Clear(self->ListA);
    Clear(self->ListB);
    Clear(self->ListC);

    FArrayData names;
    Clear(names);
    MoveNames(self->Names, names);
    {
        FMapData map;
        Init(map);
        MoveMap(self->Map, map);
        FreeStringIntMap(&map, 0);
        if (map.SecondaryBits)
            FMemoryFree(map.SecondaryBits);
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
