// address: 0x140479550
// name: Unknown_140479550Class::Unknown_140479550
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
#include "core.h"

extern "C" void* memset(void*, int, uint64);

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
    {
        Data0 = 0;
        Data1 = 0;
        Secondary0 = 0;
        Secondary1 = 0;
        FirstFreeIndex = -1;
        NumFreeIndices = 0;
        Hash = 0;
        HashSize = 0;
    }

    __forceinline Unknown_Map(int32)
    {
        memset(&Data0, 0, 8);
        memset(&Data1, 0, 8);
        memset(&Secondary0, 0, 8);
        memset(&Secondary1, 0, 8);
        memset(&FirstFreeIndex, 0xff, 4);
        NumFreeIndices = 0;
        Hash = 0;
        HashSize = 0;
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
    return Unknown_Map(0);
}
