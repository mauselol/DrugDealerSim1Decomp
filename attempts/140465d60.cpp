// address: 0x140465d60
// name: Unknown_140465d60
// attempt: 34 of 398 bytes right, 38 of 95 instructions match
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: VTable_141fa2348 = 0x141fa2348
#include "core.h"

struct FSetBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FHashAllocation
{
    int32 Inline[2];
    int32* Secondary;
};

struct FEffectSet
{
    void* Data;
    int32 Num;
    int32 Max;
    FSetBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FSetBits* bits, int32 prevMax);
void DestroyEffectSetElements(void* elements);
void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);
extern char VTable_141fa2348;

struct Unknown_140465d60_Object
{
    void* vtable;
    uint8 unknown_008[0x328];
    FName names_330[6];
    FEffectSet set_360;
    FName names_3b0[2];
    TArray<uint8> list_3c0;
    TArray<uint8> list_3d0;
    TArray<uint8> list_3e0;
    TArray<uint8> list_3f0;
    TArray<uint8> list_400;
    uint8 unknown_410[0x8];
    uint8 set_418[0x40];
    TArray<uint8> list_458;
    FName names_468[2];
};

static inline int32* HashBuckets(FHashAllocation* hash)
{
    return (int32*)((uint64)hash->Secondary | (uint64)(hash->Secondary ? nullptr : hash->Inline));
}
static inline void EmptyBits(FSetBits* bits)
{
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
}

static inline void ClearName(FName& name)
{
    name.Index = 0;
    name.Number = 0;
}

static inline void EmptySet(FEffectSet* set)
{
    set->Num = 0;
    if (set->Max != 0)
        ResizeSetElements(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags);
    for (int32 i = 0, count = set->HashSize; i < count; ++i)
        HashBuckets(&set->Hash)[i & (set->HashSize - 1)] = -1;
}

static inline void FreeList(TArray<uint8>& list)
{
    if (list.Data)
        FMemoryFree(list.Data);
}

void Unknown_140465d60(Unknown_140465d60_Object* self)
{
    FEffectSet* set = &self->set_360;
    self->vtable = &VTable_141fa2348;
    EmptySet(set);
    for (int32 i = 0; i < 6; ++i)
        ClearName(self->names_330[i]);
    ClearName(self->names_3b0[0]);
    ClearName(self->names_3b0[1]);
    ClearName(self->names_468[0]);
    ClearName(self->names_468[1]);
    self->list_458.Num = 0;
    FreeList(self->list_458);
    DestroyEffectSetElements(self->set_418);
    FreeList(self->list_400);
    FreeList(self->list_3f0);
    FreeList(self->list_3e0);
    FreeList(self->list_3d0);
    FreeList(self->list_3c0);
    set->HashSize = 0;
    if (set->Hash.Secondary)
        FMemoryFree(set->Hash.Secondary);
    DestroyEffectSetElements(set);
    Unknown_1402b1ce0(self);
}
