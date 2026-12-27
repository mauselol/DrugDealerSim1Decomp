// address: 0x140474420
// name: UAbsorbedSubstanceComp::DeepCopySpirit
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_Spirit.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_Spirit_StaticClass();
class UEB_Spirit* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                 uint32 internalFlags, void* templateObj, bool copyTransients,
                                                 void* instanceGraph, bool assumeTemplateIsArchetype);

static inline class UEB_Spirit* NewSpiritObject(void* outer, const wchar_t* name)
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
    void* cls = EB_Spirit_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopySpirit(class UEB_Spirit* source)
{
    if (!takenSpirit)
    {
        takenSpirit = NewSpiritObject(outerPrivate, L"TempSpiritFactors");
    }
    takenSpirit->innerType = source->innerType;
    takenSpirit->Afraid = source->Afraid;
    takenSpirit->Agrresive = source->Agrresive;
    takenSpirit->Sad = source->Sad;
    takenSpirit->Happy = source->Happy;
    takenSpirit->Calm = source->Calm;
    takenSpirit->Enraged = source->Enraged;
}
