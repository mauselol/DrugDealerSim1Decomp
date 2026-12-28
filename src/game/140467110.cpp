// address: 0x140467110
// name: sub_140467110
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

static inline void MoveArrayData(Unknown_140467110_Array& to, Unknown_140467110_Array& from)
{
    if (to.data)
        FMemoryFree(to.data);
    to.data = from.data;
    from.data = 0;
}

static inline void MoveArrayCounts(Unknown_140467110_Array& to, Unknown_140467110_Array& from)
{
    to.num = from.num;
    to.max = from.max;
    from.num = 0;
    from.max = 0;
}

Unknown_140467110_Struct& sub_140467110(Unknown_140467110_Struct& to, Unknown_140467110_Struct& from)
{
    if (&to != &from)
    {
        MoveArrayData(to.items, from.items);
        MoveArrayCounts(to.items, from.items);
        Unknown_140467110_Bits* fromBits = &from.bits;
        Unknown_140467110_Bits* toBits = &to.bits;
        auto clearHeap = [&]() { fromBits->heapData = 0; };
        if (&to.bits != &from.bits)
        {
            if (!fromBits->heapData)
                FMemory_Memcpy(toBits->inlineData, fromBits->inlineData, sizeof(toBits->inlineData));
            if (toBits->heapData)
                FMemoryFree(toBits->heapData);
            toBits->heapData = fromBits->heapData;
            clearHeap();
            toBits->numBits = fromBits->numBits;
            toBits->maxBits = fromBits->maxBits;
            fromBits->numBits = 0;
            fromBits->maxBits = 0;
        }
        to.firstFreeIndex = from.firstFreeIndex;
        to.numFreeIndices = from.numFreeIndices;
        from.numFreeIndices = 0;
        from.firstFreeIndex = -1;
    }
    return to;
}
