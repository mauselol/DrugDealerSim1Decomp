// address: 0x140474060
// name: UAbsorbedSubstanceComp::DeepCopyPerception
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: CopyPerceptionFields = 0x140473e40
#include "types/UAbsorbedSubstanceComp.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_Perception_StaticClass();
class UEB_Perception* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                     uint32 internalFlags, void* templateObj, bool copyTransients,
                                                     void* instanceGraph, bool assumeTemplateIsArchetype);
void CopyPerceptionFields(class UEB_Perception** dest, class UEB_Perception* source);

static inline class UEB_Perception* NewPerceptionObject(void* outer, const wchar_t* name)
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
    void* cls = EB_Perception_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopyPerception(class UEB_Perception* source)
{
    if (!takenPerception)
    {
        takenPerception = NewPerceptionObject(outerPrivate, L"TempPerceptionFactors");
    }
    CopyPerceptionFields(&takenPerception, source);
}
