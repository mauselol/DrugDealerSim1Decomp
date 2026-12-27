// address: 0x140473ad0
// name: UAbsorbedSubstanceComp::DeepCopyBrainFuncs
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BrainFunctions.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_BrainFuncs_StaticClass();
class UEB_BrainFunctions* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                         uint32 internalFlags, void* templateObj, bool copyTransients,
                                                         void* instanceGraph, bool assumeTemplateIsArchetype);

static inline class UEB_BrainFunctions* NewBrainFuncsObject(void* outer, const wchar_t* name)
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
    void* cls = EB_BrainFuncs_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopyBrainFuncs(class UEB_BrainFunctions* source)
{
    if (!takenBrainFuncs)
    {
        takenBrainFuncs = NewBrainFuncsObject(outerPrivate, L"TempBrainFuncsFactors");
    }
    takenBrainFuncs->innerType = source->innerType;
    takenBrainFuncs->Mathematics = source->Mathematics;
    takenBrainFuncs->Navigation = source->Navigation;
    takenBrainFuncs->Observation = source->Observation;
    takenBrainFuncs->Communication = source->Communication;
}
