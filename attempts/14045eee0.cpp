// address: 0x14045eee0
// name: Unknown_14045eee0
// attempt: 46 of 168 bytes right, 12 of 41 instructions match
// A constructor of an unknown class: vtable 0x141fa36d8, same base call and flag clear as Unknown_14045e5a0.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa36d8 = 0x141fa36d8
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void Unknown_141174200(void* self);
void FMemoryFree(void* ptr);
extern uint64 VTable_141fa36d8;

struct FPair
{
    void* A;
    void* B;
};

static inline void Assign(FPair& to, const FPair& from)
{
    if (&to != &from)
    {
        to.A = from.A;
        to.B = from.B;
    }
}

static inline void Assign(TArray<void*>& to, const TArray<void*>& from)
{
    if (&to != &from)
    {
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
    }
}

void* Unknown_14045eee0(void* self)
{
    uint8* p = (uint8*)self;
    struct { FPair Pair; TArray<void*> List; } empty;
    Unknown_141174200(self);
    p[0x34] &= 0xfd;
    *(void**)p = &VTable_141fa36d8;
    *(void**)(p + 0x328) = 0;
    TArray<void*>& list = *(TArray<void*>*)(p + 0x330);
    *(int32*)(p + 0x340) = 0;
    list.Data = 0;
    list.Num = 0;
    list.Max = 0;
    *(uint16*)(p + 0x344) = 1;
    *(void**)(p + 0x348) = 0;
    *(int32*)(p + 0x350) = 0;
    FPair& pair = *(FPair*)(p + 0x358);
    pair.A = 0;
    pair.B = 0;
    empty.Pair.A = 0;
    empty.Pair.B = 0;
    Assign(pair, empty.Pair);
    empty.List.Data = 0;
    empty.List.Num = 0;
    empty.List.Max = 0;
    Assign(list, empty.List);
    return p;
}
