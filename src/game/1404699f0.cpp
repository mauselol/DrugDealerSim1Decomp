// address: 0x1404699f0
// name: ATS_Manager::BeginPlay
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: sub_140467110 = 0x140467110
// uses: Unknown_1404671f0 = 0x1404671f0
// uses: Unknown_1404674b0 = 0x1404674b0
// uses: ATS_Manager::CreateUpgradesIndex = 0x1404718e0
// uses: FreeIntStringMap = 0x140474730
// uses: ATS_Manager::RecalcTunnelsRates = 0x140487d50
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141178e40 = 0x141178e40
#include "types/ATS_Manager.h"

// The element types as in Unknown_1404674b0 and Unknown_1404671f0, which move the maps.
struct FElementWithStringAt0
{
    FString String;                                             // 0x0
    uint8 unknown_10[0x10];
};

struct FElementWithStringAt8
{
    uint8 unknown_00[0x8];
    FString String;                                             // 0x8
    uint8 unknown_18[0x8];
};

typedef TSparseStorage<FElementWithStringAt0> FStringAt0Array;
typedef TSparseStorage<FElementWithStringAt8> FStringAt8Array;

// A TSet, or the TSet inside a TMap.
template <class TSparse>
struct TSetLayout
{
    TSparse Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

typedef TSetLayout<FStringAt0Array> FStringMapLayout;
typedef TSetLayout<FStringAt8Array> FIntStringMapLayout;
typedef TSetLayout<FSparseElements> FSetLayout;

void Unknown_141178e40(void* self);
void FMemoryFree(void* ptr);
FStringAt0Array& Unknown_1404674b0(FStringAt0Array& to, FStringAt0Array& from);
FStringAt8Array& Unknown_1404671f0(FStringAt8Array& to, FStringAt8Array& from);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void FreeStringIntMap(void* map, int32 value);
void FreeIntStringMap(void* map, int32 value);
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void TArrayFloatResizeGrow(void* arr, int32 prevNum);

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

// New containers, nested as in Unreal so that each part is constructed by its own constructor.
namespace {
struct FNewArray : TArray<void>
{
    __forceinline FNewArray() { ConstructArray(*this); }
};

struct FNewBits : FAllocationBits
{
    __forceinline FNewBits() { ConstructBits(*this); }
};

struct FNewBuckets : FSetHashBuckets
{
    __forceinline FNewBuckets() { Secondary = nullptr; }
};

struct FNewSparse
{
    FNewArray Elements;
    FNewBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    __forceinline FNewSparse() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

struct FNewSet
{
    FNewSparse Sparse;
    FNewBuckets Hash;
    int32 HashSize;
    __forceinline FNewSet() : HashSize(0) {}
};

// TMap has no constructor of its own, so TMap() zeroes the whole object before the set inside is constructed.
struct FNewMap
{
    FNewSet Set;
};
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

static inline void DestroyItem(FTS_EntrenceData& entrance)
{
    if (entrance.EntrenceName.Text.Data)
        FMemoryFree(entrance.EntrenceName.Text.Data);
}

static inline void DestroyItem(FTS_ConnectionData& connection)
{
    if (connection.UpgradesLog.Data)
        FMemoryFree(connection.UpgradesLog.Data);
    if (connection.PayLog.Data)
        FMemoryFree(connection.PayLog.Data);
}

// list = TArray<...>() for items that own memory.
template <class T>
static inline void ResetItems(TArray<T>& list)
{
    TArray<T> empty;
    ConstructArray(empty);
    if (&list != &empty)
    {
        T* item = list.Data;
        for (int32 count = list.Num; count != 0; --count)
        {
            DestroyItem(*item);
            ++item;
        }
        MoveArray(list, empty);
    }
}

// map = TMap<...>(). Each map type has its own functions that move and empty the elements.
template <class TSparse>
static __forceinline void ResetMap(TSetLayout<TSparse>& map, TSparse& (*moveElements)(TSparse& to, TSparse& from),
                                   void (*emptyElements)(void* map, int32 expected))
{
    FNewMap newMap = FNewMap();
    TSetLayout<TSparse>& empty = reinterpret_cast<TSetLayout<TSparse>&>(newMap);
    if (&map != &empty)
    {
        moveElements(map.Sparse, empty.Sparse);
        MoveBuckets(map.Hash, empty.Hash);
        map.HashSize = empty.HashSize;
    }
    empty.HashSize = 0;
    emptyElements(&empty, 0);
    if (empty.Sparse.Flags.SecondaryData)
        FMemoryFree(empty.Sparse.Flags.SecondaryData);
    if (empty.Sparse.Elements.Data)
        FMemoryFree(empty.Sparse.Elements.Data);
}

// Unlike for the maps above, the game reads the bucket pointer only once when it moves a set.
static inline void MoveSetBuckets(FSetHashBuckets& to, FSetHashBuckets& from)
{
    int32* buckets = from.Secondary;
    if (!buckets)
        to.Inline = from.Inline;
    if (to.Secondary)
        FMemoryFree(to.Secondary);
    to.Secondary = buckets;
    from.Secondary = nullptr;
}

static inline void MoveSet(FSetLayout& to, FSetLayout& from)
{
    if (&to != &from)
    {
        sub_140467110(to.Sparse, from.Sparse);
        MoveSetBuckets(to.Hash, from.Hash);
        to.HashSize = from.HashSize;
    }
}

static inline void DestroySet(FSetLayout& set)
{
    set.HashSize = 0;
    set.Sparse.Elements.Num = 0;
    if (set.Sparse.Elements.Max)
        ResizeSetElements(&set.Sparse, 0);
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
    EmptyBits(set.Sparse.Flags, 0);
    if (set.Sparse.Flags.SecondaryData)
        FMemoryFree(set.Sparse.Flags.SecondaryData);
    if (set.Sparse.Elements.Data)
        FMemoryFree(set.Sparse.Elements.Data);
}

// set = TSet<...>(): the set's constructor leaves the unused inline bucket uninitialised, and the move copies it.
static inline void ResetSet(FSetLayout& set)
{
    FNewSet newSet;
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newSet);
    MoveSet(set, empty);
    DestroySet(empty);
}

// map = TMap<int32, int32>()
static inline void ResetIntMap(FSetLayout& map)
{
    FNewMap newMap = FNewMap();
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newMap);
    MoveSet(map, empty);
    DestroySet(empty);
}

template <class T>
static inline void Add(TArray<T>& list, const T& value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

void ATS_Manager::BeginPlay()
{
    Unknown_141178e40(this);

    ResetMap(reinterpret_cast<FStringMapLayout&>(EntrancesIndex_raw), Unknown_1404674b0, FreeStringIntMap);
    ResetMap(reinterpret_cast<FIntStringMapLayout&>(EntrencesReverseIndex_raw), Unknown_1404671f0, FreeIntStringMap);
    ResetItems(EntrencesData);
    ResetSet(reinterpret_cast<FSetLayout&>(MapUserEntrences_raw));
    ResetItems(EntConnections);
    ResetMap(reinterpret_cast<FStringMapLayout&>(EntDataIndex_raw), Unknown_1404674b0, FreeStringIntMap);
    ResetIntMap(reinterpret_cast<FSetLayout&>(UpgradesIndex_raw));
    ResetArray(dugReportSteps);
    ResetArray(raidReportSteps);
    ResetArray(RaidLog);
    ResetArray(SaveSpace0);
    ResetArray(SaveSpace1);
    ResetArray(SaveSpace2);
    ResetArray(SaveSpace3);

    lastRecalcDay = -1.0;
    RecalcTunnelsRates();
    workStartDayFraction = StartWorkingHour / 24.0;
    workEndDayFraction = EndWorkingHour / 24.0;
    CreateUpgradesIndex();
    if (DEARaidSeekDeep.Num <= 0)
        Add(DEARaidSeekDeep, DEARaidSeekBaseDeep);
    if (DEARaidSeekSpeed.Num <= 0)
        Add(DEARaidSeekSpeed, DEARaidSeekSpeedMetersPerGameHour);
}
