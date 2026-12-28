// address: 0x140479550
// name: Unknown_140479550Class::Unknown_140479550
// attempt: 47 of 181 bytes right, 25 of 46 instructions match
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
#include "core.h"

// Laid out like a TMap; only the fields the game sets are named.
struct Unknown_Map
{
    int32 Num0, Num1, Num2, Num3;
    int32 unknown_10, unknown_14, unknown_18, unknown_1c;
    int32 Secondary0, Secondary1, NumBits, MaxBits;
    int32 FirstFreeIndex, NumFreeIndices;
    int32 unknown_38, unknown_3c;
    int32 Hash0, Hash1, HashSize, unknown_4c;
};

static __forceinline Unknown_Map MakeEmpty()
{
    Unknown_Map map;
    map.Num0 = 0; map.Num1 = 0; map.Num2 = 0; map.Num3 = 0;
    map.Secondary0 = 0; map.Secondary1 = 0; map.NumBits = 0; map.MaxBits = 0;
    map.FirstFreeIndex = -1;
    map.NumFreeIndices = 0;
    map.Hash0 = 0; map.Hash1 = 0;
    map.HashSize = 0;
    return map;
}

struct Unknown_14047b1a0Class
{
    bool Unknown_14047b1a0(int32 first, int32 second);
    Unknown_Map Unknown_1404778a0(int32 first, int32 second, Unknown_Map fallback);
};

struct Unknown_140479550Class
{
    uint8 unknown_00[0x30];
    Unknown_14047b1a0Class* inner;

    Unknown_Map Unknown_140479550(int32 index);
};

Unknown_Map Unknown_140479550Class::Unknown_140479550(int32 index)
{
    Unknown_14047b1a0Class* map = inner;
    if (map->Unknown_14047b1a0(index, 10))
        return map->Unknown_1404778a0(index, 10, MakeEmpty());
    return MakeEmpty();
}
