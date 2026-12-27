// address: 0x140473fb0
// name: UAbsorbedSubstance::DeepCopyPerception
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: CopyPerceptionFields = 0x140473e40
#include "types/UAbsorbedSubstance.h"
#include "types/UEB_Perception.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_Perception_StaticClass();
UEB_Perception* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                               uint32 internalFlags, void* templateObj, bool copyTransients,
                                               void* instanceGraph, bool assumeTemplateIsArchetype);
void CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source);

static inline UEB_Perception* NewTempPerception(UAbsorbedSubstance* outer, const wchar_t* nameStr)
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
    void* cls = EB_Perception_StaticClass();
    return StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstance::DeepCopyPerception(UEB_Perception* source)
{
    if (!takenPerception)
        takenPerception = NewTempPerception(this, L"TempPerceptionFactors");
    CopyPerceptionFields(&takenPerception, source);
}
