// address: 0x140473cf0
// name: UAbsorbedSubstanceComp::DeepCopyHealth
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BodyHealth.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_BodyHealth_StaticClass();
class UEB_BodyHealth* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                     uint32 internalFlags, void* templateObj, bool copyTransients,
                                                     void* instanceGraph, bool assumeTemplateIsArchetype);

static inline class UEB_BodyHealth* NewBodyHealthObject(void* outer, const wchar_t* name)
{
    FName tmp;
    FName fname = *FNameConstruct(&tmp, name, 1);
    if (*(uint64*)&fname == 0)
    {
        NewObjectEmptyNameError(
            outer,
            L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
            L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
            L"instead.");
    }
    void* cls = EB_BodyHealth_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopyHealth(class UEB_BodyHealth* source)
{
    if (!takenHealth)
    {
        takenHealth = NewBodyHealthObject(outerPrivate, L"TempHealthFactors");
    }
    takenHealth->innerType = source->innerType;
    takenHealth->nervousSystem = source->nervousSystem;
    takenHealth->digestiveSystem = source->digestiveSystem;
    takenHealth->urinaryTract = source->urinaryTract;
    takenHealth->liver = source->liver;
    takenHealth->kidneys = source->kidneys;
    takenHealth->circulatory = source->circulatory;
    takenHealth->respiratory = source->respiratory;
    takenHealth->heart = source->heart;
}
