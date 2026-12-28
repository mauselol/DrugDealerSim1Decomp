// address: 0x140479550
// name: Unknown_140479550Class::Unknown_140479550
// attempt: 162 of 181 bytes right, 45 of 46 instructions match
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
#include "core.h"

// Laid out like a TMap; only the fields the game sets are named.
struct Unknown_Map
{
    uint64 Data0;
    uint64 Data1;
    uint64 unknown_10;
    uint64 unknown_18;
    uint64 Secondary0;
    uint64 Secondary1;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    uint64 unknown_38;
    uint64 Hash;
    int32 HashSize;
    int32 unknown_4c;

    __forceinline Unknown_Map()
        : FirstFreeIndex(-1), Data0(0), Data1(0), Secondary0(0), Secondary1(0), NumFreeIndices(0), Hash(0), HashSize(0)
    {
    }
};

struct Unknown_14047b1a0Class
{
    bool Unknown_14047b1a0(int32 first, int32 second);
    Unknown_Map Unknown_1404778a0(int32 first, int32 second, const Unknown_Map& fallback);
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
        return map->Unknown_1404778a0(index, 10, Unknown_Map());
    return Unknown_Map();
}








