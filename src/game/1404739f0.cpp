// address: 0x1404739f0
// name: UAbsorbedSubstance::DeepCopyBrainFuncs
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstance.h"
#include "types/UEB_BrainFunctions.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_BrainFuncs_StaticClass();
UEB_BrainFunctions* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                  uint32 internalFlags, void* templateObj, bool copyTransients,
                                                  void* instanceGraph, bool assumeTemplateIsArchetype);

void UAbsorbedSubstance::DeepCopyBrainFuncs(UEB_BrainFunctions* source)
{
    if (!takenBrainFuncs)
    {
        FName tempName;
        FName name = *FNameConstruct(&tempName, L"TempBrainFuncsFactors", 1);
        // The game tests both FName fields as one 64-bit value.
        if (*(uint64*)&name == 0)
        {
            NewObjectEmptyNameError(
                this, L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
                      L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
                      L"instead.");
        }
        void* cls = EB_BrainFuncs_StaticClass();
        takenBrainFuncs = StaticConstructObject_Internal(cls, this, name, 0, 0, nullptr, false, nullptr, false);
    }

    takenBrainFuncs->innerType = source->innerType;
    takenBrainFuncs->Mathematics = source->Mathematics;
    takenBrainFuncs->Navigation = source->Navigation;
    takenBrainFuncs->Observation = source->Observation;
    takenBrainFuncs->Communication = source->Communication;
}
