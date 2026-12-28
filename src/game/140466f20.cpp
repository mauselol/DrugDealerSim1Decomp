// address: 0x140466f20
// name: Unknown_140466f20
// Move assignment of an unknown struct: a 0x38 byte container moved by sub_140467110, then what
// looks like a one-element inline allocator (inline value, heap pointer) and a count.
// uses: sub_140467110 = 0x140467110
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void FMemoryFree(void* ptr);

struct Unknown_140466f20_Allocator
{
    int32 inlineValue;   // 0x38
    void* heapData;      // 0x40
};

static inline void MoveAllocator(Unknown_140466f20_Allocator& to, Unknown_140466f20_Allocator& from)
{
    if (!from.heapData)
        to.inlineValue = from.inlineValue;
    if (to.heapData)
        FMemoryFree(to.heapData);
    to.heapData = from.heapData;
    from.heapData = 0;
}

struct Unknown_140466f20_Struct
{
    FSparseElements Sparse;
    Unknown_140466f20_Allocator allocator;  // 0x38
    int32 HashSize;                        // 0x48
};

FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);

Unknown_140466f20_Struct* Unknown_140466f20(Unknown_140466f20_Struct* to, Unknown_140466f20_Struct* from)
{
    if (to != from)
    {
        sub_140467110(to->Sparse, from->Sparse);
        MoveAllocator(to->allocator, from->allocator);
        to->HashSize = from->HashSize;
        from->HashSize = 0;
    }
    return to;
}
