// address: 0x1404649e0
// name: UHumanoidComponent_Constructor
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements24 = 0x140246c80
// uses: ResizeSetElements = 0x140246e60
// uses: sub_140467110 = 0x140467110
// uses: UAbsorbedSubstance_StaticClass = 0x14049a240
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa6288 = 0x141fa6288
// uses: VTable_141fa6640 = 0x141fa6640
#include "types/UHumanoidComponent.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa6288;
extern uint64 VTable_141fa6640;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* UAbsorbedSubstance_StaticClass();
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void FMemoryFree(void* ptr);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeSetElements24(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

struct FSetLayout
{
    FSparseElements Sparse;
    FSetHashBuckets Hash;
    int32 HashSize;
};

static inline void MoveAllocator(FSetHashBuckets& to, FSetHashBuckets& from)
{
    int32* data = from.Secondary;
    if (!data)
        to.Inline = from.Inline;
    if (to.Secondary)
        FMemoryFree(to.Secondary);
    to.Secondary = data;
    from.Secondary = nullptr;
}

template <class T>
static inline void InitArray(TArray<T>& elements)
{
    elements.Data = nullptr;
    elements.Num = 0;
    elements.Max = 0;
}

template <class T>
static inline void MoveArray(TArray<T>& to, TArray<T>& from)
{
    if (&to != &from)
    {
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
        InitArray(from);
    }
}

static inline void InitStorage(FSparseElements& set)
{
    InitArray(set.Elements);
    auto& flags = set.Flags;
    flags.SecondaryData = nullptr;
    flags.NumBits = 0;
    flags.MaxBits = 0;
}

static inline void InitIndices(FSetLayout& set)
{
    auto& hash = set.Hash;
    int32& hashSize = set.HashSize;
    set.Sparse.FirstFreeIndex = -1;
    set.Sparse.NumFreeIndices = 0;
    hash.Secondary = nullptr;
    hashSize = 0;
}

static inline void InitSet(FSetLayout& set)
{
    InitStorage(set.Sparse);
    InitIndices(set);
}

static __forceinline void ResetSet(FSetLayout& set, FSetLayout& empty, void (*resize)(void*, int32))
{
    InitSet(empty);
    if (&set != &empty)
    {
        sub_140467110(set.Sparse, empty.Sparse);
        MoveAllocator(set.Hash, empty.Hash);
        set.HashSize = empty.HashSize;
    }
    empty.HashSize = 0;
    auto& sparse = empty.Sparse;
    sparse.Elements.Num = 0;
    if (sparse.Elements.Max)
        resize(&sparse, 0);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
    sparse.Flags.NumBits = 0;
    if (sparse.Flags.MaxBits)
    {
        sparse.Flags.MaxBits = 0;
        ResizeBitArray(&sparse.Flags, 0);
    }
    if (sparse.Flags.SecondaryData)
        FMemoryFree(sparse.Flags.SecondaryData);
    if (sparse.Elements.Data)
        FMemoryFree(sparse.Elements.Data);
}

static __forceinline void ResetSubstanceMap(FSetLayout& set)
{
    // Value-initializing the map also clears its inline storage.
    FSetLayout empty{};
    ResetSet(set, empty, ResizeSetElements24);
}

template <class T>
static __forceinline T* CreateSubobject(void* self, const wchar_t* label, void* (*staticClass)())
{
    FName tmp;
    // ConstructSubobject takes the two FName fields in a single register.
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = staticClass();
    return (T*)ConstructSubobject(self, name, cls, cls, true, false, false);
}

UHumanoidComponent* UHumanoidComponent_Constructor(void* self)
{
    auto* comp = static_cast<UHumanoidComponent*>(self);
    void* initializer = Unknown_14073aa70(self);
    Unknown_14126f590(self, initializer);

    // The UActorComponent prefix holds both vtables and the primary tick flags.
    *(void**)self = &VTable_141fa6288;
    auto* base = static_cast<uint8*>(self);
    auto& taken = *(FSetLayout*)comp->inBodySubstances_raw;
    InitStorage(taken.Sparse);
    *(void**)(base + 0x28) = &VTable_141fa6640;
    InitIndices(taken);
    InitArray(comp->removedSubstances);
    InitSet(*(FSetLayout*)comp->addictionList_raw);
    InitSet(*(FSetLayout*)comp->toleranceList_raw);

    base[0x3c] |= 2;
    // The fields on either side of the tick counters are not reflected.
    *(int32*)comp->unknown_228 = 0;
    comp->framesPassed = 0;
    comp->tickTime = 0.0f;
    *(float*)comp->unknown_234 = 1.0f;

    auto* recovery = CreateSubobject<UEB_BodyHealth>(comp, L"BodyHealthRecoveryFactors", EB_BodyHealth_StaticClass);
    comp->bodyHealthRecovery = recovery;
    recovery->nervousSystem = 0.0f;
    recovery->digestiveSystem = 0.0f;
    recovery->urinaryTract = 0.0f;
    recovery->liver = 0.0f;
    recovery->kidneys = 0.0f;
    recovery->circulatory = 0.0f;
    recovery->respiratory = 0.0f;
    recovery->heart = 0.0f;

    auto* health = CreateSubobject<UEB_BodyHealth>(comp, L"BodyHealthValues", EB_BodyHealth_StaticClass);
    comp->bodyHealth = health;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;

    auto* spirit = CreateSubobject<UEB_Spirit>(comp, L"SpiritValues", EB_Spirit_StaticClass);
    comp->spiritAttitude = spirit;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.1f;
    spirit->Calm = 0.1f;
    spirit->Enraged = 0.0f;

    auto* perception = CreateSubobject<UEB_Perception>(comp, L"PerceptionValues", EB_Perception_StaticClass);
    comp->Perception = perception;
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

    auto* brain = CreateSubobject<UEB_BrainFunctions>(comp, L"BrainFunctionsValues", EB_BrainFuncs_StaticClass);
    comp->brainFuncs = brain;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    auto* physical = CreateSubobject<UEB_Physical>(comp, L"PhysicalValues", EB_Physical_StaticClass);
    comp->physcials = physical;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;

    {
        FSetLayout empty;
        ResetSet(taken, empty, ResizeSetElements);
    }
    {
        TArray<UAbsorbedSubstance*> empty{};
        MoveArray(comp->removedSubstances, empty);
    }
    ResetSubstanceMap(*(FSetLayout*)comp->addictionList_raw);
    ResetSubstanceMap(*(FSetLayout*)comp->toleranceList_raw);

    comp->tempCalcFactors = CreateSubobject<UAbsorbedSubstance>(comp, L"tempCalcFactors", UAbsorbedSubstance_StaticClass);
    return comp;
}
