// address: 0x14047c400
// name: UAbsorbedSubstanceComp::InitFactorHandler
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void* EB_BodyHealth_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Perception_StaticClass();
void* EB_Physical_StaticClass();
void* EB_Spirit_StaticClass();
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                      uint32 internalFlags, void* templateObj, bool copyTransients,
                                      void* instanceGraph, bool assumeTemplateIsArchetype);

static inline void* NewObject(void* outer, FName name, void* (*staticClass)())
{
    // The game tests both halves of FName in one 64-bit comparison.
    if (*(uint64*)&name == 0)
        NewObjectEmptyNameError(outer,
            L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
            L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
            L"instead.");
    void* cls = staticClass();
    return StaticConstructObject_Internal(cls, outer, name, 0, 0, nullptr, false, nullptr, false);
}

template<class T>
static inline T* EnsureFactors(T*& dest, void*& outer, const wchar_t* label, void* (*staticClass)())
{
    if (!dest)
    {
        void* owner = outer;
        FName name;
        dest = static_cast<T*>(NewObject(owner, *FNameConstruct(&name, label, 1), staticClass));
    }
    return dest;
}

void UAbsorbedSubstanceComp::InitFactorHandler()
{
    UEB_BodyHealth* health = EnsureFactors(takenHealth, outerPrivate, L"TempCalcHealthFactors", EB_BodyHealth_StaticClass);
    health->nervousSystem = 0.0f;
    health->digestiveSystem = 0.0f;
    health->urinaryTract = 0.0f;
    health->liver = 0.0f;
    health->kidneys = 0.0f;
    health->circulatory = 0.0f;
    health->respiratory = 0.0f;
    health->heart = 0.0f;
    UEB_Spirit* spirit = EnsureFactors(takenSpirit, outerPrivate, L"TempCalcSpiritFactors", EB_Spirit_StaticClass);
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.0f;
    spirit->Calm = 0.0f;
    spirit->Enraged = 0.0f;
    UEB_Perception* perception = EnsureFactors(takenPerception, outerPrivate, L"TempCalcPerceptionFactors", EB_Perception_StaticClass);
    perception->soundHal = 0.0f;
    perception->VoiceHal = 0.0f;
    perception->Scotomas = 0.0f;
    perception->ColorTrans = 0.0f;
    perception->SizeTrans = 0.0f;
    perception->Contours = 0.0f;
    perception->ImgCreation = 0.0f;
    perception->SelfHearthHear = 0.0f;
    perception->TimeMultiplier = 1.0f;
    perception->FOVMultiplier = 1.0f;
    perception->THC = 0.0f;
    perception->THCSativa = 0.0f;
    perception->Amfetamina = 0.0f;
    perception->Metaamfetamina = 0.0f;
    perception->MDMA = 0.0f;
    perception->Ergolina = 0.0f;
    perception->Tryptamina = 0.0f;
    perception->Psylocybina = 0.0f;
    perception->Alkaloid = 0.0f;
    perception->Diamorfina = 0.0f;
    perception->Piperydyna = 0.0f;
    UEB_BrainFunctions* brain = EnsureFactors(takenBrainFuncs, outerPrivate, L"TempCalcBrainFuncsFactors", EB_BrainFuncs_StaticClass);
    brain->Mathematics = 0.0f;
    brain->Navigation = 0.0f;
    brain->Observation = 0.0f;
    brain->Communication = 0.0f;
    UEB_Physical* physical = EnsureFactors(takenPhysical, outerPrivate, L"TempCalcPhysicalFactors", EB_Physical_StaticClass);
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;
}
