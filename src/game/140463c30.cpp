// address: 0x140463c30
// name: Unknown_140463c30
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_1404674b0 = 0x1404674b0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

// The same element type as in Unknown_1404674b0, which moves this map.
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

// UNextSingleton::InitSystemsActors creates these and fills in Names.
struct FSystemActorsGroup
{
    TArray<FString> Names;                                      // 0x00
    FStringMapLayout unknown_010;                               // 0x10
    TArray<void*> unknown_060;                                  // 0x60
    TArray<void*> unknown_070;                                  // 0x70
    TArray<void*> unknown_080;                                  // 0x80
    int32 unknown_090;                                          // 0x90
    bool unknown_094;                                           // 0x94
    double Min[3];                                              // 0x98
    double Max[3];                                              // 0xb0
    int32 unknown_0c8;                                          // 0xc8
    int32 unknown_0cc;                                          // 0xcc
    float unknown_0d0;                                          // 0xd0
};

static_assert(sizeof(FSystemActorsGroup) == 0xd8, "layout");

void FMemoryFree(void* ptr);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
FStringAt0Array& Unknown_1404674b0(FStringAt0Array& to, FStringAt0Array& from);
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

static inline void ConstructSet(FStringMapLayout& set)
{
    ConstructArray(set.Sparse.Elements);
    ConstructBits(set.Sparse.Flags);
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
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

static inline void FreeStrings(TArray<FString>& list)
{
    FString* text = list.Data;
    for (int32 count = list.Num; count != 0; --count)
    {
        if (text->Text.Data)
            FMemoryFree(text->Text.Data);
        ++text;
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

static inline void ResetStrings(TArray<FString>& list)
{
    TArray<FString> empty;
    ConstructArray(empty);
    if (&list != &empty)
    {
        FreeStrings(list);
        MoveArray(list, empty);
    }
}

// map = TMap<...>(): the map's constructor is defaulted, so the temporary is zeroed before the set inside is built.
static inline void ResetMap(FStringMapLayout& map)
{
    FStringMapLayout empty = {};
    ConstructSet(empty);
    MoveSet(map, empty);
    empty.HashSize = 0;
    FreeStringIntMap(&empty, 0);
    if (empty.Sparse.Flags.SecondaryData)
        FMemoryFree(empty.Sparse.Flags.SecondaryData);
    if (empty.Sparse.Elements.Data)
        FMemoryFree(empty.Sparse.Elements.Data);
}

FSystemActorsGroup* Unknown_140463c30(FSystemActorsGroup* self)
{
    ConstructArray(self->Names);
    ConstructSet(self->unknown_010);
    ConstructArray(self->unknown_060);
    ConstructArray(self->unknown_070);
    ConstructArray(self->unknown_080);

    ResetStrings(self->Names);
    ResetMap(self->unknown_010);
    ResetArray(self->unknown_060);
    ResetArray(self->unknown_070);
    ResetArray(self->unknown_080);

    self->unknown_090 = 0;
    // An empty box: any position added later replaces both corners.
    self->Min[0] = 1000000.0;
    self->Min[1] = 1000000.0;
    self->Min[2] = 1000000.0;
    self->Max[0] = -1000000.0;
    self->Max[1] = -1000000.0;
    self->Max[2] = -1000000.0;
    self->unknown_094 = false;
    self->unknown_0c8 = 0;
    self->unknown_0cc = 0;
    self->unknown_0d0 = 0.0f;
    return self;
}
