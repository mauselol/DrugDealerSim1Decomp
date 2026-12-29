// address: 0x14046a340
// name: UAbsorbedSubstanceComp_BeginPlay
// Runs Unknown_141273a20 on the object, then gives six referenced objects a pair of numbers each.
// uses: Unknown_141273a20 = 0x141273a20
#include "core.h"

struct Unknown_14046a340_Item
{
    uint8 unknown_00[0xf0];
    int32 unknown_f0;       // 0xf0
    int32 unknown_f4;       // 0xf4
};

struct Unknown_14046a340_Struct
{
    uint8 unknown_00[0x130];
    Unknown_14046a340_Item* items[6];   // 0x130
};

void Unknown_141273a20(void* obj);

static inline void Set(Unknown_14046a340_Item* item, int32 first, int32 second)
{
    item->unknown_f0 = first;
    item->unknown_f4 = second;
}

void UAbsorbedSubstanceComp_BeginPlay(Unknown_14046a340_Struct* obj)
{
    Unknown_141273a20(obj);
    Set(obj->items[0], 1, 20);
    Set(obj->items[1], 2, 20);
    Set(obj->items[2], 3, 10);
    Set(obj->items[3], 4, 25);
    Set(obj->items[4], 5, 20);
    Set(obj->items[5], 6, 10);
}
