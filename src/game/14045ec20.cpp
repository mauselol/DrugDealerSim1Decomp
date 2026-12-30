// address: 0x14045ec20
// name: ABU_ManagerActor_Constructor
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_1404674b0 = 0x1404674b0
// uses: sub_1404748d0 = 0x1404748d0
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa30e0 = 0x141fa30e0
#include "types/ABU_ManagerActor.h"

// The same element type as in Unknown_1404674b0, which moves these maps.
struct FElementWithStringAt0
{
    FString String;                                             // 0x0
    uint8 unknown_10[0x10];
};

typedef TSparseStorage<FElementWithStringAt0> FStringAt0Array;

// The TSet inside a TMap.
struct FStringMapLayout
{
    FStringAt0Array Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

void* Unknown_141174200(void* self);
extern char VTable_141fa30e0;
void FMemoryFree(void* ptr);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
FStringAt0Array& Unknown_1404674b0(FStringAt0Array& to, FStringAt0Array& from);
void sub_1404748d0(void* map, int32 expected);
void FreeStringIntMap(void* map, int32 value);

// The containers below follow Unreal's own constructors, which the compiler inlined here.
template <class T>
static inline void ConstructArray(TArray<T>& list)
{
    list.Data = nullptr;
    list.Num = 0;
    list.Max = 0;
}

static inline void EmptyBits(FAllocationBits& flags, int32 expectedBits)
{
    flags.NumBits = 0;
    if (flags.MaxBits != expectedBits)
    {
        flags.MaxBits = expectedBits;
        ResizeBitArray(&flags, 0);
    }
}

// TBitArray's constructor clears the fields and then calls Init, which empties the array once more.
static inline void ConstructBits(FAllocationBits& flags)
{
    flags.SecondaryData = nullptr;
    flags.NumBits = 0;
    flags.MaxBits = 0;
    EmptyBits(flags, 0);
}

static inline void ConstructSparse(FStringAt0Array& sparse)
{
    ConstructArray(sparse.Elements);
    ConstructBits(sparse.Flags);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
}

static inline void ConstructSet(FStringMapLayout& set)
{
    ConstructSparse(set.Sparse);
    set.Hash.Secondary = nullptr;
    set.HashSize = 0;
}

static inline void MoveBuckets(FSetHashBuckets& to, FSetHashBuckets& from)
{
    if (!from.Secondary)
        to.Inline = from.Inline;
    if (to.Secondary)
        FMemoryFree(to.Secondary);
    to.Secondary = from.Secondary;
    from.Secondary = nullptr;
}

static inline void MoveSet(FStringMapLayout& to, FStringMapLayout& from)
{
    if (&to != &from)
    {
        Unknown_1404674b0(to.Sparse, from.Sparse);
        MoveBuckets(to.Hash, from.Hash);
        to.HashSize = from.HashSize;
    }
}

template <class T>
static inline void MoveArray(TArray<T>& to, TArray<T>& from)
{
    if (to.Data)
        FMemoryFree(to.Data);
    to.Data = from.Data;
    to.Num = from.Num;
    to.Max = from.Max;
    ConstructArray(from);
}

// list = TArray<...>()
template <class T>
static inline void ResetArray(TArray<T>& list)
{
    TArray<T> empty;
    ConstructArray(empty);
    if (&list != &empty)
        MoveArray(list, empty);
}

// Each map type has its own function that empties the elements.
// map = TMap<...>(): the map's constructor is defaulted, so the temporary is zeroed before the set inside is built.
static __forceinline void ResetMap(FStringMapLayout& map, void (*emptyElements)(void* map, int32 expected))
{
    FStringMapLayout empty = {};
    ConstructSet(empty);
    MoveSet(map, empty);
    empty.HashSize = 0;
    emptyElements(&empty, 0);
    if (empty.Sparse.Flags.SecondaryData)
        FMemoryFree(empty.Sparse.Flags.SecondaryData);
    if (empty.Sparse.Elements.Data)
        FMemoryFree(empty.Sparse.Elements.Data);
}

ABU_ManagerActor* ABU_ManagerActor_Constructor(ABU_ManagerActor* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa30e0;

    self->MainBuildingTargetPtr = nullptr;
    ConstructArray(self->UpgradeLines);
    ConstructSet(reinterpret_cast<FStringMapLayout&>(self->SeenUpgrades_raw));
    ConstructArray(self->SaveSpace);
    self->HasMainLine = false;
    ConstructArray(self->MainLineName.Text);
    self->ReadyToUse = false;
    ConstructSet(reinterpret_cast<FStringMapLayout&>(self->LineNameIndex_raw));
    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->tickFlags |= 2;

    ResetArray(self->UpgradeLines);
    ResetMap(reinterpret_cast<FStringMapLayout&>(self->LineNameIndex_raw), sub_1404748d0);
    ResetMap(reinterpret_cast<FStringMapLayout&>(self->SeenUpgrades_raw), FreeStringIntMap);
    ResetArray(self->SaveSpace);
    return self;
}
