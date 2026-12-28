// address: 0x140467110
// name: sub_140467110
// attempt: 39 of 209 bytes right, 14 of 59 instructions match
// Move assignment of an unknown container: an array, a bit array with inline storage and a free list.
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memcpy = 0x141e3e33e
#include "core.h"

void FMemoryFree(void* ptr);
void FMemory_Memcpy(void* to, const void* from, uint64 size);

struct Unknown_140467110_Array
{
    void* data;
    int32 num;
    int32 max;
};

struct Unknown_140467110_Bits
{
    uint32 inlineData[4];
    void* heapData;
    int32 numBits;
    int32 maxBits;
};

struct Unknown_140467110_Struct
{
    Unknown_140467110_Array items;
    Unknown_140467110_Bits bits;
    int32 firstFreeIndex;
    int32 numFreeIndices;
};

static inline void Move(Unknown_140467110_Array& from, Unknown_140467110_Array& to)
{
    if (to.data)
        FMemoryFree(to.data);
    to.data = from.data;
    from.data = 0;
    to.num = from.num;
    to.max = from.max;
    from.num = 0;
    from.max = 0;
}

static inline void Move(Unknown_140467110_Bits& from, Unknown_140467110_Bits& to)
{
    if (&to != &from)
    {
        if (!from.heapData)
            FMemory_Memcpy(to.inlineData, from.inlineData, sizeof(to.inlineData));
        if (to.heapData)
            FMemoryFree(to.heapData);
        to.heapData = from.heapData;
        from.heapData = 0;
        to.numBits = from.numBits;
        to.maxBits = from.maxBits;
        from.numBits = 0;
        from.maxBits = 0;
    }
}

Unknown_140467110_Struct& sub_140467110(Unknown_140467110_Struct& to, Unknown_140467110_Struct& from)
{
    if (&to != &from)
    {
        Move(from.items, to.items);
        Move(from.bits, to.bits);
        to.firstFreeIndex = from.firstFreeIndex;
        to.numFreeIndices = from.numFreeIndices;
        from.numFreeIndices = 0;
        from.firstFreeIndex = -1;
    }
    return to;
}
