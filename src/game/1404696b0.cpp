// address: 0x1404696b0
// name: Unknown_1404696b0
// Looks like AHumanoidActor's BeginPlay: full health, then empties the substances and addiction data.
// uses: Unknown_141178e40 = 0x141178e40
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: AbsorbedSubstanceComp_StaticClass = 0x14049abb0
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: TArrayAddictionMarkResizeTo = 0x14048bce0
#include "types/AHumanoidActor.h"
#include "types/UEB_BodyHealth.h"
#include "types/UAddictionComp.h"

struct FSetBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FHashAllocator
{
    int32 Inline;
    uint8 unknown_004[0x4];
    int32* Secondary;
};

struct FSet
{
    void* Data;
    int32 Num;
    int32 Max;
    FSetBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

void Unknown_141178e40(void* self);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* AbsorbedSubstanceComp_StaticClass();
UAbsorbedSubstanceComp* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                       uint32 internalFlags, void* templateObj, bool copyTransients,
                                                       void* instanceGraph, bool assumeTemplateIsArchetype);
void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FSetBits* bits, int32 prevMax);
void TArrayAddictionMarkResizeTo(TArray<FAddictionMark>* arr, int32 newMax);

static inline UAbsorbedSubstanceComp* NewTempCalcFactors(AHumanoidActor* outer, const wchar_t* nameStr)
{
    FName tempName;
    FName name = *FNameConstruct(&tempName, nameStr, 1);
    if (*(uint64*)&name == 0)
    {
        NewObjectEmptyNameError(
            outer, L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
                   L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
                   L"instead.");
    }
    void* cls = AbsorbedSubstanceComp_StaticClass();
    return StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false);
}

static inline int32* GetAllocation(FHashAllocator* hash)
{
    uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
    return (int32*)((uint64)hash->Secondary | (inlineMask & (uint64)&hash->Inline));
}

static inline int32& Bucket(FSet* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & (set->HashSize - 1)];
}

static inline void EmptyBits(FSetBits* bits)
{
    bits->NumBits = 0;
    if (bits->MaxBits != 0)
    {
        bits->MaxBits = 0;
        ResizeBitArray(bits, 0);
    }
}

static inline void EmptySet(FSet* set)
{
    set->Num = 0;
    if (set->Max != 0)
        ResizeSetElements(set, 0);
    set->FirstFreeIndex = -1;
    set->NumFreeIndices = 0;
    EmptyBits(&set->Flags);
    for (int32 i = 0, size = set->HashSize; i < size; ++i)
        Bucket(set, i) = -1;
}

static inline void EmptyMarks(TArray<FAddictionMark>& marks)
{
    marks.Num = 0;
    if (marks.Max != 0)
        TArrayAddictionMarkResizeTo(&marks, 0);
}

void Unknown_1404696b0(AHumanoidActor* actor)
{
    Unknown_141178e40(actor);
    if (!actor->tempCalcFactors)
        actor->tempCalcFactors = NewTempCalcFactors(actor, L"tempCalcFactors");
    UEB_BodyHealth* health = actor->bodyHealth;
    actor->checkValue = 2;
    health->nervousSystem = 100.0f;
    health->digestiveSystem = 100.0f;
    health->urinaryTract = 100.0f;
    health->liver = 100.0f;
    health->kidneys = 100.0f;
    health->circulatory = 100.0f;
    health->respiratory = 100.0f;
    health->heart = 100.0f;
    EmptySet((FSet*)actor->inBodySubstances_raw);
    EmptyMarks(actor->AddictionData->AddictionData);
    EmptyMarks(actor->ToleranceData->AddictionData);
}
