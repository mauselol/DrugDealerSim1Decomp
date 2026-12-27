// address: 0x140474210
// name: UAbsorbedSubstanceComp::DeepCopyPhysical
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_Physical.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_Physical_StaticClass();
class UEB_Physical* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                   uint32 internalFlags, void* templateObj, bool copyTransients,
                                                   void* instanceGraph, bool assumeTemplateIsArchetype);

static inline class UEB_Physical* NewPhysicalObject(void* outer, const wchar_t* name)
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
    void* cls = EB_Physical_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopyPhysical(class UEB_Physical* source)
{
    if (!takenPhysical)
    {
        takenPhysical = NewPhysicalObject(outerPrivate, L"TempPhysicalFactors");
    }
    takenPhysical->innerType = source->innerType;
    takenPhysical->MovementSpeed = source->MovementSpeed;
    takenPhysical->staminaMultiplier = source->staminaMultiplier;
    takenPhysical->MovementCoordination = source->MovementCoordination;
    takenPhysical->IrisDisfunction = source->IrisDisfunction;
    takenPhysical->Seizures = source->Seizures;
}
