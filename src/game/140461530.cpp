// address: 0x140461530
// name: ATS_Manager_Constructor
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: DestroySetElements = 0x140465c10
// uses: sub_140467110 = 0x140467110
// uses: Unknown_1404671f0 = 0x1404671f0
// uses: Unknown_1404674b0 = 0x1404674b0
// uses: FreeIntStringMap = 0x140474730
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa7ab0 = 0x141fa7ab0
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

struct FSetElements
{
    uint8* Data;                                                // 0x0
    int32 Num;                                                  // 0x8
    int32 Max;                                                  // 0xc
    FAllocationBits Flags;
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

void* Unknown_141174200(void* self);
extern char VTable_141fa7ab0;
void FMemoryFree(void* ptr);
FStringAt0Array& Unknown_1404674b0(FStringAt0Array& to, FStringAt0Array& from);
FStringAt8Array& Unknown_1404671f0(FStringAt8Array& to, FStringAt8Array& from);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void FreeStringIntMap(void* map, int32 value);
void FreeIntStringMap(void* map, int32 value);
void DestroySetElements(FSetElements* elements);
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);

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

template <class TSparse>
static inline void ConstructSparse(TSparse& sparse)
{
    ConstructArray(sparse.Elements);
    ConstructBits(sparse.Flags);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
}

template <class TSparse>
static inline void ConstructSet(TSetLayout<TSparse>& set)
{
    ConstructSparse(set.Sparse);
    set.Hash.Secondary = nullptr;
    set.HashSize = 0;
}

// The same containers as temporaries, nested as in Unreal so that each part is constructed by its own constructor.
namespace {
struct FNewArray : TArray<void>
{
    __forceinline FNewArray() { ConstructArray(*this); }
};

struct FNewBits : FAllocationBits
{
    __forceinline FNewBits() { ConstructBits(*this); }
};

// The one temporary where the compiler called TBitArray's constructor instead of inlining it.
struct FNewBitsByCall : FAllocationBits
{
    __forceinline FNewBitsByCall() { Unknown_14045dca0(this, false, 0); }
};

struct FNewBuckets : FSetHashBuckets
{
    __forceinline FNewBuckets() { Secondary = nullptr; }
};

template <class TBits>
struct TNewSparse
{
    FNewArray Elements;
    TBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    __forceinline TNewSparse() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

template <class TBits>
struct TNewSet
{
    TNewSparse<TBits> Sparse;
    FNewBuckets Hash;
    int32 HashSize;
    __forceinline TNewSet() : HashSize(0) {}
};

// TMap has no constructor of its own, so TMap() zeroes the whole object before the set inside is constructed.
template <class TBits>
struct TNewMap
{
    TNewSet<TBits> Set;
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

static inline void DestroyBuckets(FSetHashBuckets& hash)
{
    if (hash.Secondary)
        FMemoryFree(hash.Secondary);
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

static inline void DestroyItem(FTS_ConnectionWorkUpgrade& upgrade)
{
    FSetLayout& connections = reinterpret_cast<FSetLayout&>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    DestroyBuckets(connections.Hash);
    DestroySetElements(reinterpret_cast<FSetElements*>(&connections.Sparse));
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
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
    TNewMap<FNewBits> newMap = TNewMap<FNewBits>();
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
    TNewSet<FNewBits> newSet;
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newSet);
    MoveSet(set, empty);
    DestroySet(empty);
}

// map = TMap<int32, int32>()
static inline void ResetIntMap(FSetLayout& map)
{
    TNewMap<FNewBitsByCall> newMap = TNewMap<FNewBitsByCall>();
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newMap);
    MoveSet(map, empty);
    DestroySet(empty);
}

ATS_Manager* ATS_Manager_Constructor(ATS_Manager* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa7ab0;

    ConstructSet(reinterpret_cast<FStringMapLayout&>(self->EntrancesIndex_raw));
    ConstructSet(reinterpret_cast<FStringMapLayout&>(self->EntDataIndex_raw));
    self->TempDebA = false;
    self->TempDebB = false;
    self->TempDebC = false;
    ConstructSet(reinterpret_cast<FIntStringMapLayout&>(self->EntrencesReverseIndex_raw));
    ConstructArray(self->EntrencesData);
    self->NextIndexGen = 0;
    self->raidDifficultyLevel = 0;
    ConstructArray(self->RaidedEntrances);
    self->InstanceReady = false;
    ConstructArray(self->SaveSpace0);
    ConstructArray(self->SaveSpace1);
    ConstructArray(self->SaveSpace2);
    ConstructArray(self->SaveSpace3);
    ConstructSet(reinterpret_cast<FSetLayout&>(self->MapUserEntrences_raw));
    ConstructArray(self->EntConnections);
    ConstructArray(self->AvailableConnectionUpgrades);
    ConstructSet(reinterpret_cast<FSetLayout&>(self->UpgradesIndex_raw));
    self->BaseStartWorkers = 2;
    self->BaseWorkersEffieciency = 1.0f;
    self->PricePerHour = 50.0f;
    self->MeterDigBasePrice = 0.0f;
    self->MeterDigSpeedPerWorkerPerGameHour = 0.35f;
    self->DigTimeHours = 0.1f;
    self->MinDigTimeHoursAbsClamp = 0.01f;
    self->WorkersWalkBaseSpeedMetersPerGameHour = 1600.0f;
    self->MinWorkersWalkSpeedAbsClamp = 160.0f;
    self->DugReportStepProgress = 0.1f;
    self->NewEntrencePrice = 5000.0f;
    self->EntranceRaidRecoveryPrice = 5000.0f;
    self->RespectWorkingHours = true;
    self->StartWorkingHour = 10.0f;
    self->EndWorkingHour = 19.0f;
    self->EntranceClass.Class = nullptr;
    self->DEARaidSeekSpeedMetersPerGameHour = 3200.0f;
    self->MinDEASeekSpeedAbsClamp = 1200.0f;
    self->AfterRaidCoolDownHours = 0.5f;
    self->DEARaidSeekBaseDeep = 1;
    ConstructArray(self->DEARaidSeekDeep);
    ConstructArray(self->DEARaidSeekSpeed);
    self->DEARaidReportStepProgress = 0.25f;
    ConstructArray(self->RaidLog);
    self->workStartDayFraction = 0.0;
    self->workEndDayFraction = 0.0;
    self->lastRecalcDay = -1.0;
    self->fRDT = 0.0f;
    self->TempDigDistancePerc = 0.0f;
    self->LastMoneyTake = 0.0f;
    self->LastDugDistance = 0.0f;
    self->LastMoneyAmount = 0.0f;
    self->LastEndRaidTime = 0.0f;
    ConstructArray(self->dugReportSteps);
    ConstructArray(self->raidReportSteps);
    self->LastRaidConnectionLoss = 0;
    self->LastRaidEntrancesLoss = 0;
    self->LastRaidUpgradeLoss = 0;
    self->DebugDigSpeedFactor = 1.0f;
    self->StateRecalcMinTime = 2.0f;
    self->StateRecalcMinFrames = 60;
    self->NonCalcFrames = 0;
    self->NonCalcTime = 0.0f;
    self->TunnelsBeeingRaided = false;
    self->HasCooldownLock = false;
    self->RaidReported = false;
    self->ParallelMethodExecutionTest = 0;

    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->tickFlags |= 2;

    ResetMap(reinterpret_cast<FStringMapLayout&>(self->EntrancesIndex_raw), Unknown_1404674b0, FreeStringIntMap);
    ResetMap(reinterpret_cast<FIntStringMapLayout&>(self->EntrencesReverseIndex_raw), Unknown_1404671f0, FreeIntStringMap);
    ResetItems(self->EntrencesData);
    ResetSet(reinterpret_cast<FSetLayout&>(self->MapUserEntrences_raw));
    ResetItems(self->EntConnections);
    ResetMap(reinterpret_cast<FStringMapLayout&>(self->EntDataIndex_raw), Unknown_1404674b0, FreeStringIntMap);
    ResetItems(self->AvailableConnectionUpgrades);
    ResetIntMap(reinterpret_cast<FSetLayout&>(self->UpgradesIndex_raw));
    ResetArray(self->DEARaidSeekDeep);
    ResetArray(self->DEARaidSeekSpeed);
    ResetArray(self->dugReportSteps);
    ResetArray(self->raidReportSteps);
    ResetArray(self->SaveSpace0);
    ResetArray(self->SaveSpace1);
    ResetArray(self->SaveSpace2);
    ResetArray(self->SaveSpace3);
    return self;
}
