// address: 0x140473890
// name: UAbsorbedSubstanceComp::DeepCopyBaseF
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_BaseFactors_StaticClass = 0x1404a1330
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BaseFactors.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_BaseFactors_StaticClass();
class UEB_BaseFactors* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                                      uint32 internalFlags, void* templateObj, bool copyTransients,
                                                      void* instanceGraph, bool assumeTemplateIsArchetype);

static inline class UEB_BaseFactors* NewBaseFactorsObject(void* outer, const wchar_t* name)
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
    void* cls = EB_BaseFactors_StaticClass();
    return StaticConstructObject_Internal(cls, outer, fname, 0, 0, 0, false, 0, false);
}

void UAbsorbedSubstanceComp::DeepCopyBaseF(class UEB_BaseFactors* source)
{
    if (!takenBase)
    {
        takenBase = NewBaseFactorsObject(outerPrivate, L"TempBaseFactors");
    }
    takenBase->Strength = source->Strength;
    takenBase->purity = source->purity;
    takenBase->Quality = source->Quality;
    takenBase->addictiveness = source->addictiveness;
    takenBase->toleranceFactor = source->toleranceFactor;
    takenBase->effectsEffectivnessFactor = source->effectsEffectivnessFactor;
    takenBase->rateAbsorption = source->rateAbsorption;
    takenBase->rateDecomposition = source->rateDecomposition;
    takenBase->rateExcretion = source->rateExcretion;
    takenBase->junkieHunger = source->junkieHunger;
}
