// address: 0x140460380
// name: ASubstancesAndEffects_Constructor
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: Unknown_140466f20 = 0x140466f20
// uses: sub_140467110 = 0x140467110
// uses: EmptySetElements = 0x1404746d0
// uses: USDB_BodyHealthComp_InitBucketAsFactors = 0x14047bc60
// uses: USDB_BodyHealthComp::InitBucketAsMinClamp = 0x14047be50
// uses: USDB_BodyHealthComp_InitBucketAsMinClamp = 0x14047c040
// uses: USDB_BodyHealthComp_StaticClass = 0x1404a6220
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa6670 = 0x141fa6670
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"

struct FSetLayout
{
    FSparseElements Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

void* Unknown_141174200(void* self);
extern char VTable_141fa6670;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* USDB_BodyHealthComp_StaticClass();
void USDB_BodyHealthComp_InitBucketAsFactors(USDB_BodyHealthComp* self);
struct Unknown_14047c040Class;
void USDB_BodyHealthComp_InitBucketAsMinClamp(Unknown_14047c040Class* self);
void FMemoryFree(void* ptr);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
struct Unknown_140466f20_Struct;
Unknown_140466f20_Struct* Unknown_140466f20(Unknown_140466f20_Struct* to, Unknown_140466f20_Struct* from);
void EmptySetElements(FSparseElements* set, int32 expected);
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

// TSubclassOf's own assignment operator, which returns the object like any other.
template <class T>
static inline TSubclassOf<T>& SetClass(TSubclassOf<T>& to, class UClass* from)
{
    to.Class = from;
    return to;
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

static inline void ConstructSparse(FSparseElements& sparse)
{
    ConstructArray(sparse.Elements);
    ConstructBits(sparse.Flags);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
}

static inline void ConstructSet(FSetLayout& set)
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

// The compiler inlined TBitArray's constructor only in the first two temporaries and calls it in the others.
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

}

static inline void MoveBuckets(FSetHashBuckets& to, FSetHashBuckets& from)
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
        MoveBuckets(to.Hash, from.Hash);
        to.HashSize = from.HashSize;
    }
}

static inline void EmptyElements(FSparseElements& sparse)
{
    sparse.Elements.Num = 0;
    if (sparse.Elements.Max)
        ResizeSetElements(&sparse, 0);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
    EmptyBits(sparse.Flags, 0);
}

static inline void FreeElements(FSparseElements& sparse)
{
    if (sparse.Flags.SecondaryData)
        FMemoryFree(sparse.Flags.SecondaryData);
    if (sparse.Elements.Data)
        FMemoryFree(sparse.Elements.Data);
}

// set = TSet<...>(). The compiler inlined less of it with every set, so the same steps are written three times below.
// The set's constructor leaves the unused inline bucket uninitialised, and the move copies it.
template <class TBits>
static __forceinline void ResetSet(FSetLayout& set)
{
    TNewSet<TBits> newSet;
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newSet);
    MoveSet(set, empty);
    empty.HashSize = 0;
    EmptyElements(empty.Sparse);
    FreeElements(empty.Sparse);
}

static __forceinline void ResetSetCallingEmpty(FSetLayout& set)
{
    TNewSet<FNewBitsByCall> newSet;
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newSet);
    MoveSet(set, empty);
    empty.HashSize = 0;
    EmptySetElements(&empty.Sparse, 0);
    FreeElements(empty.Sparse);
}

static __forceinline void ResetSetCallingMove(FSetLayout& set)
{
    TNewSet<FNewBitsByCall> newSet;
    FSetLayout& empty = reinterpret_cast<FSetLayout&>(newSet);
    Unknown_140466f20(reinterpret_cast<Unknown_140466f20_Struct*>(&set), reinterpret_cast<Unknown_140466f20_Struct*>(&empty));
    empty.HashSize = 0;
    if (empty.Hash.Secondary)
        FMemoryFree(empty.Hash.Secondary);
    EmptySetElements(&empty.Sparse, 0);
    FreeElements(empty.Sparse);
}

static __forceinline USDB_BodyHealthComp* CreateBodyHealth(ASubstancesAndEffects* self, const wchar_t* label)
{
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = USDB_BodyHealthComp_StaticClass();
    return (USDB_BodyHealthComp*)ConstructSubobject(self, name, cls, cls, true, false, false);
}

ASubstancesAndEffects* ASubstancesAndEffects_Constructor(ASubstancesAndEffects* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa6670;

    SetClass(self->BPT_HealthObject, nullptr);
    self->HealthObject = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->StdEffectsList_raw));
    self->AutoSubstancesSearch = true;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->ActiveEffects_raw));
    self->AutoTriggeredEffectsSearch = true;
    SetClass(self->BPT_THC, nullptr);
    self->BD_THC = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_THC_raw));
    SetClass(self->BPT_THCSativa, nullptr);
    self->BD_THCSativa = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_THCSativa_raw));
    SetClass(self->BPT_Amfetamina, nullptr);
    self->BD_Amfetamina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Amfetamina_raw));
    SetClass(self->BPT_Metaamfetamina, nullptr);
    self->BD_Metaamfetamina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Metaamfetamina_raw));
    SetClass(self->BPT_MDMA, nullptr);
    self->BD_MDMA = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_MDMA_raw));
    SetClass(self->BPT_Ergolina, nullptr);
    self->BD_Ergolina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Ergolina_raw));
    SetClass(self->BPT_Tryptamina, nullptr);
    self->BD_Tryptamina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Tryptamina_raw));
    SetClass(self->BPT_Psylocybina, nullptr);
    self->BD_Psylocybina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Psylocybina_raw));
    SetClass(self->BPT_Alkaloid, nullptr);
    self->BD_Alkaloid = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Alkaloid_raw));
    SetClass(self->BPT_Diamorfina, nullptr);
    self->BD_Diamorfina = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Diamorfina_raw));
    SetClass(self->BPT_Piperydyna, nullptr);
    self->BD_Piperydyna = nullptr;
    ConstructSet(reinterpret_cast<FSetLayout&>(self->TDES_Piperydyna_raw));
    self->MajorVersion = 1;
    self->SubVersion = 1;
    self->MaxSubstances = 11;
    self->tempSubsBeingAbs = false;

    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->tickFlags |= 2;

    self->FactorDefaults = CreateBodyHealth(self, L"Factor Defaults");
    self->MinValues = CreateBodyHealth(self, L"Factor MinClamp");
    self->MaxValues = CreateBodyHealth(self, L"Factor MaxClamp");
    USDB_BodyHealthComp_InitBucketAsFactors(self->FactorDefaults);
    USDB_BodyHealthComp_InitBucketAsMinClamp((Unknown_14047c040Class*)self->MinValues);
    self->MaxValues->InitBucketAsMinClamp();
    self->selfTimer = 0.0f;

    ResetSet<FNewBits>(reinterpret_cast<FSetLayout&>(self->TDES_THC_raw));
    ResetSet<FNewBits>(reinterpret_cast<FSetLayout&>(self->TDES_THCSativa_raw));
    ResetSet<FNewBitsByCall>(reinterpret_cast<FSetLayout&>(self->TDES_Amfetamina_raw));
    ResetSet<FNewBitsByCall>(reinterpret_cast<FSetLayout&>(self->TDES_Metaamfetamina_raw));
    ResetSet<FNewBitsByCall>(reinterpret_cast<FSetLayout&>(self->TDES_MDMA_raw));
    ResetSet<FNewBitsByCall>(reinterpret_cast<FSetLayout&>(self->TDES_Ergolina_raw));
    ResetSet<FNewBitsByCall>(reinterpret_cast<FSetLayout&>(self->TDES_Tryptamina_raw));
    ResetSetCallingEmpty(reinterpret_cast<FSetLayout&>(self->TDES_Psylocybina_raw));
    ResetSetCallingEmpty(reinterpret_cast<FSetLayout&>(self->TDES_Alkaloid_raw));
    ResetSetCallingEmpty(reinterpret_cast<FSetLayout&>(self->TDES_Diamorfina_raw));
    ResetSetCallingEmpty(reinterpret_cast<FSetLayout&>(self->TDES_Piperydyna_raw));
    ResetSetCallingMove(reinterpret_cast<FSetLayout&>(self->StdEffectsList_raw));
    return self;
}
