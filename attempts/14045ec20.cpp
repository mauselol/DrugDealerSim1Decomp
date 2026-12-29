// address: 0x14045ec20
// name: ABU_ManagerActor_Constructor
// attempt: 35 of 634 bytes right, 37 of 165 instructions match
// A constructor: base constructor 0x141174200, then two maps and two arrays that are reset in the body.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa30e0 = 0x141fa30e0
// uses: sub_1404674b0 = 0x1404674b0
// uses: sub_1404748d0 = 0x1404748d0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void* Unknown_141174200(void* this_ptr);
void sub_1404674b0(void* to, void* from);
void sub_1404748d0(void* map, int32 expected);
void FreeStringIntMap(void* map, int32 expected);
void FMemoryFree(void* ptr);
extern char VTable_141fa30e0;

struct FArray
{
    void* Data;
    int32 Num;
    int32 Max;
};

struct FMap
{
    void* Data;
    int32 Num;
    int32 Max;
    uint32 InlineBits[4];
    void* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    void* Hash;
    int32 HashSize;
};

static __forceinline void Init(FArray& a)
{
    a.Data = nullptr;
    a.Num = 0;
    a.Max = 0;
}

static __forceinline void Init(FMap& m)
{
    m.Data = nullptr;
    m.Num = 0;
    m.Max = 0;
    m.SecondaryBits = nullptr;
    m.FirstFreeIndex = -1;
    m.NumBits = 0;
    m.MaxBits = 0;
    m.NumFreeIndices = 0;
    m.Hash = nullptr;
    m.HashSize = 0;
}

static __forceinline void InitTemp(FMap& m)
{
    Init(m);
    m.InlineBits[0] = m.InlineBits[1] = m.InlineBits[2] = m.InlineBits[3] = 0;
}

static __forceinline void Move(FArray& to, FArray& from)
{
    if (&to != &from)
    {
        if (to.Data) FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
        from.Data = nullptr;
        from.Num = 0;
        from.Max = 0;
    }
}

static __forceinline void Move(FMap& to, FMap& from)
{
    if (&to != &from)
    {
        sub_1404674b0(&to, &from);
        if (!from.Hash) to.InlineHash = from.InlineHash;
        if (to.Hash) FMemoryFree(to.Hash);
        to.Hash = from.Hash;
        from.Hash = nullptr;
        to.HashSize = from.HashSize;
        from.HashSize = 0;
    }
}

static __forceinline void Release(FMap& m)
{
    if (m.Hash) FMemoryFree(m.Hash);
    if (m.SecondaryBits) FMemoryFree(m.SecondaryBits);
    if (m.Data) FMemoryFree(m.Data);
}

struct FUnknown_14045ec20
{
    uint8 unknown_000[0x34];
    uint8 unknown_034_0 : 1;
    uint8 unknown_034_1 : 1;
    uint8 unknown_035[0x2f3];
    void* unknown_328;
    FArray array330;
    FMap map340;
    FArray array390;
    uint8 unknown_3a0;
    FArray array3a8;
    uint8 unknown_3b8;
    FMap map3c0;
};

void* ABU_ManagerActor_Constructor(void* this_ptr)
{
    Unknown_141174200(this_ptr);
    FUnknown_14045ec20* self = (FUnknown_14045ec20*)this_ptr;
    self->unknown_328 = nullptr;
    *(void**)this_ptr = &VTable_141fa30e0;
    Init(self->array330);
    Init(self->map340);
    Init(self->array390);
    self->unknown_3a0 = 0;
    Init(self->array3a8);
    self->unknown_3b8 = 0;
    Init(self->map3c0);
    self->unknown_034_1 = 1;
    FArray empty330;
    FArray empty390;
    {
        Init(empty330);
        Move(self->array330, empty330);
    }
    {
        FMap empty;
        InitTemp(empty);
        Move(self->map3c0, empty);
        empty.HashSize = 0;
        sub_1404748d0(&empty, 0);
        Release(empty);
    }
    {
        FMap empty;
        InitTemp(empty);
        Move(self->map340, empty);
        empty.HashSize = 0;
        FreeStringIntMap(&empty, 0);
        Release(empty);
    }
    {
        Init(empty390);
        Move(self->array390, empty390);
    }
    if (empty390.Data) FMemoryFree(empty390.Data);
    if (empty330.Data) FMemoryFree(empty330.Data);
    return this_ptr;
}
