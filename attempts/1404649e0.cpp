// address: 0x1404649e0
// name: Unknown_1404649e0
// attempt: 1719 of 1751 bytes right, 387 of 388 instructions match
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

static inline void InitStorage(FSparseElements& set)
{
    InitStorageFirst(set);
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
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
        ResizeSetElements24(&sparse, 0);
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

template <class T>
static __forceinline T* CreateSubobject(void* self, const wchar_t* label, void* (*staticClass)())
{
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = staticClass();
    return (T*)ConstructSubobject(self, name, cls, cls, true, false, false);
}

void* Unknown_1404649e0(void* self)
{
    auto* comp = static_cast<UHumanoidComponent*>(self);
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    *(void**)p = (void*)&VTable_141fa6288;

    InitSet(*(FSetLayout*)(p + 0x120));
    auto& arr = *(TArray<void*>*)(p + 0x170);
    arr.Data = nullptr;
    arr.Num = 0;
    arr.Max = 0;
    *(void**)(p + 0x28) = (void*)&VTable_141fa6640;
    InitSet(*(FSetLayout*)comp->addictionList_raw);
    InitSet(*(FSetLayout*)comp->toleranceList_raw);

    p[0x3c] |= 2;
    *(uint64*)(p + 0x228) = 0;
    *(int32*)(p + 0x230) = 0;
    *(float*)(p + 0x234) = 1.0f;

    auto* recovery = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthRecoveryFactors", EB_BodyHealth_StaticClass);
    comp->bodyHealthRecovery = recovery;
    *(uint64*)((uint8*)recovery + 0x100) = 0;
    *(uint64*)((uint8*)recovery + 0x108) = 0;
    *(uint64*)((uint8*)recovery + 0x110) = 0;
    *(uint64*)((uint8*)recovery + 0x118) = 0;

    auto* health = CreateSubobject<UEB_BodyHealth>(self, L"BodyHealthValues", EB_BodyHealth_StaticClass);
    comp->bodyHealth = health;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;

    auto* spirit = CreateSubobject<UEB_Spirit>(self, L"SpiritValues", EB_Spirit_StaticClass);
    comp->spiritAttitude = spirit;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.1f;
    spirit->Calm = 0.1f;
    spirit->Enraged = 0.0f;

    auto* perception = CreateSubobject<UEB_Perception>(self, L"PerceptionValues", EB_Perception_StaticClass);
    comp->Perception = perception;
    *(uint64*)((uint8*)perception + 0x100) = 0;
    *(uint64*)((uint8*)perception + 0x108) = 0;
    *(uint64*)((uint8*)perception + 0x110) = 0;
    *(uint64*)((uint8*)perception + 0x118) = 0;
    *(float*)((uint8*)perception + 0x120) = 1.0f;
    *(float*)((uint8*)perception + 0x124) = 1.0f;
    *(float*)((uint8*)perception + 0x128) = 0.0f;
    *(uint64*)((uint8*)perception + 0x12c) = 0;
    *(uint64*)((uint8*)perception + 0x134) = 0;
    *(uint64*)((uint8*)perception + 0x13c) = 0;
    *(uint64*)((uint8*)perception + 0x144) = 0;
    *(uint64*)((uint8*)perception + 0x14c) = 0;

    auto* brain = CreateSubobject<UEB_BrainFunctions>(self, L"BrainFunctionsValues", EB_BrainFuncs_StaticClass);
    comp->brainFuncs = brain;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    auto* physical = CreateSubobject<UEB_Physical>(self, L"PhysicalValues", EB_Physical_StaticClass);
    comp->physcials = physical;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;

    ResetSet16(*(FSetLayout*)(p + 0x120));
    {
        TArray<void*> emptyArr;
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
    ResetSet24(*(FSetLayout*)comp->addictionList_raw);
    ResetSet24(*(FSetLayout*)comp->toleranceList_raw);

    *(void**)(p + 0x220) = CreateSubobject<void>(self, L"tempCalcFactors", UAbsorbedSubstance_StaticClass);
    return self;
}
