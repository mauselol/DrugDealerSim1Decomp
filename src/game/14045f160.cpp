// address: 0x14045f160
// name: Unknown_14045f160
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
extern uint64 VTable_141fa2348;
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

struct FSetAllocator
{
    uint64 inlineValue;
    void* heapData;
};

struct FSetLayout
{
    FSparseElements Sparse;
    FSetAllocator allocator;
    int32 HashSize;
    int32 hashPad;
};

static inline void MoveAllocator(FSetAllocator& to, FSetAllocator& from)
{
    void* data = from.heapData;
    if (!data)
        *(int32*)&to.inlineValue = (int32)from.inlineValue;
    if (to.heapData)
        FMemoryFree(to.heapData);
    to.heapData = data;
    from.heapData = nullptr;
}

static inline void InitStorageFirst(FSparseElements& set)
{
    auto& elements = set.Elements;
    elements.Data = nullptr;
    elements.Num = 0;
    elements.Max = 0;
    auto& flags = set.Flags;
    flags.SecondaryData = nullptr;
    flags.NumBits = 0;
    flags.MaxBits = 0;
}

static inline void InitStorageIndices(FSparseElements& set)
{
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
}

static inline void InitStorage(FSparseElements& set)
{
    InitStorageFirst(set);
    InitStorageIndices(set);
}

static inline void InitSet(FSetLayout& set)
{
    InitStorage(set.Sparse);
    set.allocator.heapData = nullptr;
    set.HashSize = 0;
}

static __forceinline void ResetSet16(FSetLayout& set)
{
    FSetLayout empty;
    InitSet(empty);
    if (&set != &empty)
    {
        sub_140467110(set.Sparse, empty.Sparse);
        MoveAllocator(set.allocator, empty.allocator);
        set.HashSize = empty.HashSize;
    }
    empty.HashSize = 0;
    auto& sparse = empty.Sparse;
    sparse.Elements.Num = 0;
    if (sparse.Elements.Max)
        ResizeSetElements(&sparse, 0);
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

static __forceinline void ResetSet24(FSetLayout& set)
{
    FSetLayout empty;
    empty.allocator.inlineValue = 0;
    empty.HashSize = 0;
    empty.hashPad = 0;
    int32* inlineBits = (int32*)empty.Sparse.Flags.InlineData;
    inlineBits[0] = 0;
    inlineBits[1] = 0;
    inlineBits[2] = 0;
    inlineBits[3] = 0;
    InitSet(empty);
    if (&set != &empty)
    {
        sub_140467110(set.Sparse, empty.Sparse);
        MoveAllocator(set.allocator, empty.allocator);
        set.HashSize = empty.HashSize;
    }
    empty.HashSize = 0;
    auto& sparse = empty.Sparse;
    sparse.Elements.Num = 0;
    if (sparse.Elements.Max)
        ResizeSetElements(&sparse, 0);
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

static __forceinline void InitEmptyArray(TArray<float>& arr)
{
    arr.Data = nullptr;
    arr.Num = 0;
    arr.Max = 0;
}

static __forceinline void ResetFloatArray(TArray<float>& arr)
{
    TArray<float> emptyArr;
    emptyArr.Data = nullptr;
    emptyArr.Num = 0;
    emptyArr.Max = 0;
    if (&arr != &emptyArr)
    {
        if (arr.Data)
            FMemoryFree(arr.Data);
        arr.Data = nullptr;
        arr.Num = 0;
        arr.Max = 0;
    }
}

template <class T>
static __forceinline T* CreateSubobject(void* self, const wchar_t* label, void* (*staticClass)())
{
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = staticClass();
    return (T*)ConstructSubobject(self, name, cls, cls, true, false, false);
}

template <class T>
static inline T& At(void* self, int32 offset) { return *(T*)((uint8*)self + offset); }

void* Unknown_14045f160(void* self)
{
    auto* actor = static_cast<AHumanoidActor*>(self);
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    // The vtable and tick flags belong to the inherited portion of the actor.
    *(void**)p = (void*)&VTable_141fa2348;

    actor->testInt = 1;
    actor->bodyHealth = nullptr;
    actor->bodyHealthRecovery = nullptr;
    actor->spiritAttitude = nullptr;
    actor->Perception = nullptr;
    actor->brainFuncs = nullptr;
    actor->physcials = nullptr;
    FSetLayout& substances = *reinterpret_cast<FSetLayout*>(actor->inBodySubstances_raw);
    InitStorage(substances.Sparse);
    At<void*>(&substances.allocator.heapData, 0) = nullptr;
    At<int32>(&substances.HashSize, 0) = 0;
    actor->AddictionData = nullptr;
    actor->ToleranceData = nullptr;
    InitEmptyArray(actor->SaveSpace0);
    InitEmptyArray(actor->SaveSpace1);
    InitEmptyArray(actor->SaveSpace2);
    InitEmptyArray(actor->SaveSpace3);
    InitEmptyArray(actor->SaveSpace4);
    FSetLayout& concentrations = *reinterpret_cast<FSetLayout*>(actor->curConcetrations_raw);
    InitStorageFirst(concentrations.Sparse);
    // InBodySubsCount and checkValue are adjacent zeros: one qword store in the game.
    At<uint64>(&actor->InBodySubsCount, 0) = 0;
    InitStorageIndices(concentrations.Sparse);
    At<void*>(&concentrations.allocator.heapData, 0) = nullptr;
    At<int32>(&concentrations.HashSize, 0) = 0;

    p[0x34] |= 2;
    actor->tempCalcFactors = nullptr;
    actor->SAEptr = nullptr;
    // The types of the private fields after SAEptr are still unknown.
    *(uint64*)(p + 0x478) = 0;
    *(uint64*)(p + 0x480) = 0;
    At<uint8>(self, 0x498) = 0;
    *(float*)(p + 0x488) = 1.0f;
    actor->NonCalcMinFrames = 10;
    actor->NonCalcMinTime = 0.5f;
    actor->SomeDebugInteger = 0;

    auto* recovery = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthRecoveryFactors", EB_BodyHealth_StaticClass);
    actor->bodyHealthRecovery = recovery;
    recovery->nervousSystem = 0.0f;
    recovery->digestiveSystem = 0.0f;
    recovery->urinaryTract = 0.0f;
    recovery->liver = 0.0f;
    recovery->kidneys = 0.0f;
    recovery->circulatory = 0.0f;
    recovery->respiratory = 0.0f;
    recovery->heart = 0.0f;

    auto* health = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthValues", EB_BodyHealth_StaticClass);
    actor->bodyHealth = health;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;

    auto* spirit = CreateSubobject<UEB_Spirit>(self, L"SpiritValues", EB_Spirit_StaticClass);
    actor->spiritAttitude = spirit;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.1f;
    spirit->Calm = 0.1f;
    spirit->Enraged = 0.0f;

    auto* perception = CreateSubobject<UEB_Perception>(self, L"PerceptionValues", EB_Perception_StaticClass);
    actor->Perception = perception;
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
    actor->brainFuncs = brain;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    auto* physical = CreateSubobject<UEB_Physical>(self, L"PhysicalValues", EB_Physical_StaticClass);
    actor->physcials = physical;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;

    ResetSet16(substances);

    // 140499b70.cpp declares Unknown_14049b490 as void; its class-pointer return is still used here.
    actor->AddictionData = (UAddictionComp*)CreateSubobject<void>(self, L"AddictionDataProvider", (void* (*)())Unknown_14049b490);
    actor->ToleranceData = (UAddictionComp*)CreateSubobject<void>(self, L"ToleranceDataProvider", (void* (*)())Unknown_14049b490);
    auto* tempCalc = CreateSubobject<UAbsorbedSubstanceComp>(self, L"tempCalcFactors", AbsorbedSubstanceComp_StaticClass);
    actor->tempCalcFactors = tempCalc;
    tempCalc->InitFactorHandler();

    ResetSet24(concentrations);

    ResetFloatArray(actor->SaveSpace0);
    ResetFloatArray(actor->SaveSpace1);
    ResetFloatArray(actor->SaveSpace2);
    ResetFloatArray(actor->SaveSpace3);
    ResetFloatArray(actor->SaveSpace4);

    actor->checkValue = 1;
    return self;
}
