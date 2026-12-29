// address: 0x140465d60
// name: AHumanoidActor_Destructor
// attempt: 382 of 398 bytes right, 93 of 95 instructions match
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: VTable_141fa2348 = 0x141fa2348
#include "core.h"

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void DestroyEffectSetElements(void* elements);
void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);
extern char VTable_141fa2348;

struct FHashAllocation
{
    int32 Inline;
    uint8 unknown_004[0x4];
    int32* Secondary;
};

struct FEffectSet
{
    void* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash;
    int32 HashSize;
};

template <class T> static __forceinline T* IfAThenAElseB(T* A, T* B)
{
    return reinterpret_cast<T*>(reinterpret_cast<int64>(A) | (-(int64)!A & reinterpret_cast<int64>(B)));
}

static __forceinline int32* GetAllocation(FHashAllocation* hash)
{
    return IfAThenAElseB<int32>(hash->Secondary, &hash->Inline);
}

static inline int32& Bucket(FEffectSet* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & (set->HashSize - 1)];
}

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
    FEffectSet set_418;
    FName names_468[2];
};

static inline void EmptyBits(FAllocationBits* bits)
{
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
}

static inline void ClearHash(FEffectSet* set)
{
    for (int32 i = 0, size = set->HashSize; i < size; ++i)
    {
        int32* buckets = GetAllocation(&set->Hash);
        buckets[i & (set->HashSize - 1)] = -1;
    }
}

static inline void ResetEffectSet(FEffectSet* set)
{
    set->Num = 0;
    if (set->Max != 0)
        ResizeSetElements(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags);
    ClearHash(set);
}

static inline void ClearEffectSet(FEffectSet& set)
{
    set.HashSize = 0;
    FHashAllocation* hash = &set.Hash;
    if (hash->Secondary)
        FMemoryFree(hash->Secondary);
    DestroyEffectSetElements(&set);
}

static inline void ClearName(FName& name)
{
    name.Index = 0;
    name.Number = 0;
}

static inline void FreeList(TArray<uint8>& list)
{
    if (list.Data)
        FMemoryFree(list.Data);
}

void AHumanoidActor_Destructor(void* ptr)
{
    Unknown_140465d60_Object* self = (Unknown_140465d60_Object*)ptr;
    self->vtable = &VTable_141fa2348;
    ResetEffectSet(&self->set_360);
    ClearName(self->names_330[0]);
    ClearName(self->names_330[1]);
    ClearName(self->names_330[2]);
    ClearName(self->names_330[3]);
    ClearName(self->names_330[4]);
    ClearName(self->names_330[5]);
    ClearName(self->names_3b0[0]);
    ClearName(self->names_3b0[1]);
    ClearName(self->names_468[0]);
    ClearName(self->names_468[1]);
    ClearEffectSet(self->set_418);
    FreeList(self->list_400);
    FreeList(self->list_3f0);
    FreeList(self->list_3e0);
    FreeList(self->list_3d0);
    FreeList(self->list_3c0);
    ClearEffectSet(self->set_360);
    Unknown_1402b1ce0(self);
}
