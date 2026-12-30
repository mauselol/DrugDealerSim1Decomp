// address: 0x14045f160
// name: AHumanoidActor_Constructor
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: sub_140467110 = 0x140467110
// uses: UAbsorbedSubstanceComp::InitFactorHandler = 0x14047c400
// uses: AbsorbedSubstanceComp_StaticClass = 0x14049abb0
// uses: Unknown_14049b490 = 0x14049b490
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa2348 = 0x141fa2348
#include "types/AHumanoidActor.h"
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void* Unknown_141174200(void* self);
extern char VTable_141fa2348;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* AbsorbedSubstanceComp_StaticClass();
void Unknown_14049b490();
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void FMemoryFree(void* ptr);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

// A TSet, or the TSet inside a TMap.
struct FSetLayout
{
    FSparseElements Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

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

static inline void MoveSet(FSetLayout& to, FSetLayout& from)
{
    if (&to != &from)
    {
        sub_140467110(to.Sparse, from.Sparse);
        MoveBuckets(to.Hash, from.Hash);
        to.HashSize = from.HashSize;
    }
}

// set = TSet<...>(): the set's constructor leaves the unused inline bucket uninitialised, and the move copies it.
static inline void ResetSet(FSetLayout& set)
{
    FSetLayout empty;
    ConstructSet(empty);
    MoveSet(set, empty);
    DestroySet(empty);
}

// map = TMap<...>(): the map's constructor is defaulted, so the temporary is zeroed before the set inside is built.
static inline void ResetMap(FSetLayout& map)
{
    FSetLayout empty = {};
    ConstructSet(empty);
    MoveSet(map, empty);
    DestroySet(empty);
}

static inline void ResetFloatArray(TArray<float>& arr)
{
    TArray<float> emptyArr;
    ConstructArray(emptyArr);
    if (&arr != &emptyArr)
    {
        if (arr.Data)
            FMemoryFree(arr.Data);
        ConstructArray(arr);
    }
}

template <class T>
static inline T* CreateSubobject(void* self, const wchar_t* label, void* (*staticClass)())
{
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = staticClass();
    return (T*)ConstructSubobject(self, name, cls, cls, true, false, false);
}

AHumanoidActor* AHumanoidActor_Constructor(AHumanoidActor* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa2348;

    self->testInt = 1;
    self->bodyHealth = nullptr;
    self->bodyHealthRecovery = nullptr;
    self->spiritAttitude = nullptr;
    self->Perception = nullptr;
    self->brainFuncs = nullptr;
    self->physcials = nullptr;
    FSetLayout& substances = *reinterpret_cast<FSetLayout*>(self->inBodySubstances_raw);
    ConstructSet(substances);
    self->AddictionData = nullptr;
    self->ToleranceData = nullptr;
    ConstructArray(self->SaveSpace0);
    ConstructArray(self->SaveSpace1);
    ConstructArray(self->SaveSpace2);
    ConstructArray(self->SaveSpace3);
    ConstructArray(self->SaveSpace4);
    FSetLayout& concentrations = *reinterpret_cast<FSetLayout*>(self->curConcetrations_raw);
    self->InBodySubsCount = 0;
    self->checkValue = 0;
    ConstructSet(concentrations);

    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->unknown_000[0x34] |= 2;
    self->tempCalcFactors = nullptr;
    self->SAEptr = nullptr;
    // The private fields after SAEptr have no reflected names.
    self->unknown_478 = 0;
    self->unknown_47c = 0;
    self->unknown_480 = 0.0f;
    self->unknown_484 = 0;
    self->unknown_488 = 1.0f;
    self->NonCalcMinFrames = 10;
    self->NonCalcMinTime = 0.5f;
    self->SomeDebugInteger = 0;
    self->unknown_498 = 0;

    auto* recovery = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthRecoveryFactors", EB_BodyHealth_StaticClass);
    self->bodyHealthRecovery = recovery;
    recovery->nervousSystem = 0.0f;
    recovery->digestiveSystem = 0.0f;
    recovery->urinaryTract = 0.0f;
    recovery->liver = 0.0f;
    recovery->kidneys = 0.0f;
    recovery->circulatory = 0.0f;
    recovery->respiratory = 0.0f;
    recovery->heart = 0.0f;

    auto* health = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthValues", EB_BodyHealth_StaticClass);
    self->bodyHealth = health;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;

    auto* spirit = CreateSubobject<UEB_Spirit>(self, L"SpiritValues", EB_Spirit_StaticClass);
    self->spiritAttitude = spirit;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.1f;
    spirit->Calm = 0.1f;
    spirit->Enraged = 0.0f;

    auto* perception = CreateSubobject<UEB_Perception>(self, L"PerceptionValues", EB_Perception_StaticClass);
    self->Perception = perception;
    perception->soundHal = 0.0f;
    perception->VoiceHal = 0.0f;
    perception->Scotomas = 0.0f;
    perception->ColorTrans = 0.0f;
    perception->SizeTrans = 0.0f;
    perception->Contours = 0.0f;
    perception->ImgCreation = 0.0f;
    perception->SelfHearthHear = 0.0f;
    perception->TimeMultiplier = 1.0f;
    perception->FOVMultiplier = 1.0f;
    perception->THC = 0.0f;
    perception->THCSativa = 0.0f;
    perception->Amfetamina = 0.0f;
    perception->Metaamfetamina = 0.0f;
    perception->MDMA = 0.0f;
    perception->Ergolina = 0.0f;
    perception->Tryptamina = 0.0f;
    perception->Psylocybina = 0.0f;
    perception->Alkaloid = 0.0f;
    perception->Diamorfina = 0.0f;
    perception->Piperydyna = 0.0f;

    auto* brain = CreateSubobject<UEB_BrainFunctions>(self, L"BrainFunctionsValues", EB_BrainFuncs_StaticClass);
    self->brainFuncs = brain;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    auto* physical = CreateSubobject<UEB_Physical>(self, L"PhysicalValues", EB_Physical_StaticClass);
    self->physcials = physical;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;

    ResetSet(substances);

    // The NoRegister wrapper declares this getter void, but both paths return the class pointer.
    auto addictionClass = reinterpret_cast<void* (*)()>(Unknown_14049b490);
    self->AddictionData = CreateSubobject<UAddictionComp>(self, L"AddictionDataProvider", addictionClass);
    self->ToleranceData = CreateSubobject<UAddictionComp>(self, L"ToleranceDataProvider", addictionClass);
    self->tempCalcFactors = CreateSubobject<UAbsorbedSubstanceComp>(self, L"tempCalcFactors", AbsorbedSubstanceComp_StaticClass);
    self->tempCalcFactors->InitFactorHandler();

    ResetMap(concentrations);

    ResetFloatArray(self->SaveSpace0);
    ResetFloatArray(self->SaveSpace1);
    ResetFloatArray(self->SaveSpace2);
    ResetFloatArray(self->SaveSpace3);
    ResetFloatArray(self->SaveSpace4);

    self->checkValue = 1;
    return self;
}
