// address: 0x140483120
// name: UHumanoidComponent::NoticeDrugTook
// attempt: 1538 of 1548 bytes right, 330 of 331 instructions match
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: UAbsorbedSubstance_StaticClass = 0x14049a240
// uses: EB_BaseFactors_StaticClass = 0x1404a1330
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: CopyPerceptionFields = 0x140473e40
// uses: gNextSingleton = 0x142dab208
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: AddAbsorbedSubstance = 0x14045a870
#include "types/UHumanoidComponent.h"
#include "types/UAbsorbedSubstance.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags, uint32 internalFlags,
                                     void* templateObj, bool copyTransients, void* instanceGraph,
                                     bool assumeTemplateIsArchetype);
void* UAbsorbedSubstance_StaticClass();
void* EB_BaseFactors_StaticClass();
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source);
void AddAbsorbedSubstance(void* set, int32* outId, UAbsorbedSubstance** element, bool* alreadyIn);
extern UNextSingleton* gNextSingleton;

template <class T>
static __forceinline T* NewSub(void* outer, const wchar_t* nameStr, void* (*staticClass)())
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
    void* cls = staticClass();
    return (T*)StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false);
}

static __forceinline void CopyBase(UAbsorbedSubstance* self, UEB_BaseFactors* source)
{
    UEB_BaseFactors*& target = self->takenBase;
    if (!target)
        target = NewSub<UEB_BaseFactors>(self, L"TempBaseFactors", EB_BaseFactors_StaticClass);
    self->takenBase->Strength = source->Strength;
    self->takenBase->purity = source->purity;
    self->takenBase->Quality = source->Quality;
    self->takenBase->addictiveness = source->addictiveness;
    self->takenBase->toleranceFactor = source->toleranceFactor;
    self->takenBase->effectsEffectivnessFactor = source->effectsEffectivnessFactor;
    self->takenBase->rateAbsorption = source->rateAbsorption;
    self->takenBase->rateDecomposition = source->rateDecomposition;
    self->takenBase->rateExcretion = source->rateExcretion;
    self->takenBase->junkieHunger = source->junkieHunger;
}

static __forceinline void CopyHealth(UAbsorbedSubstance* self, UEB_BodyHealth* source)
{
    if (!self->takenHealth)
        self->takenHealth = NewSub<UEB_BodyHealth>(self, L"TempHealthFactors", EB_BodyHealth_StaticClass);
    self->takenHealth->innerType = source->innerType;
    self->takenHealth->nervousSystem = source->nervousSystem;
    self->takenHealth->digestiveSystem = source->digestiveSystem;
    self->takenHealth->urinaryTract = source->urinaryTract;
    self->takenHealth->liver = source->liver;
    self->takenHealth->kidneys = source->kidneys;
    self->takenHealth->circulatory = source->circulatory;
    self->takenHealth->respiratory = source->respiratory;
    self->takenHealth->heart = source->heart;
}

static __forceinline void CopySpirit(UAbsorbedSubstance* self, UEB_Spirit* source)
{
    if (!self->takenSpirit)
        self->takenSpirit = NewSub<UEB_Spirit>(self, L"TempSpiritFactors", EB_Spirit_StaticClass);
    self->takenSpirit->innerType = source->innerType;
    self->takenSpirit->Afraid = source->Afraid;
    self->takenSpirit->Agrresive = source->Agrresive;
    self->takenSpirit->Sad = source->Sad;
    self->takenSpirit->Happy = source->Happy;
    self->takenSpirit->Calm = source->Calm;
    self->takenSpirit->Enraged = source->Enraged;
}

static __forceinline void CopyBrain(UAbsorbedSubstance* self, UEB_BrainFunctions* source)
{
    if (!self->takenBrainFuncs)
        self->takenBrainFuncs = NewSub<UEB_BrainFunctions>(self, L"TempBrainFuncsFactors", EB_BrainFuncs_StaticClass);
    self->takenBrainFuncs->innerType = source->innerType;
    self->takenBrainFuncs->Mathematics = source->Mathematics;
    self->takenBrainFuncs->Navigation = source->Navigation;
    self->takenBrainFuncs->Observation = source->Observation;
    self->takenBrainFuncs->Communication = source->Communication;
}

static __forceinline void CopyPhysical(UAbsorbedSubstance* self, UEB_Physical* source)
{
    if (!self->takenPhysical)
        self->takenPhysical = NewSub<UEB_Physical>(self, L"TempPhysicalFactors", EB_Physical_StaticClass);
    self->takenPhysical->innerType = source->innerType;
    self->takenPhysical->MovementSpeed = source->MovementSpeed;
    self->takenPhysical->staminaMultiplier = source->staminaMultiplier;
    self->takenPhysical->MovementCoordination = source->MovementCoordination;
    self->takenPhysical->IrisDisfunction = source->IrisDisfunction;
    self->takenPhysical->Seizures = source->Seizures;
}

static __forceinline void CopyPerception(UAbsorbedSubstance* self, UEB_Perception* source)
{
    if (!self->takenPerception)
        self->takenPerception = NewSub<UEB_Perception>(self, L"TempPerceptionFactors", EB_Perception_StaticClass);
    CopyPerceptionFields(&self->takenPerception, source);
}

static __forceinline float CurrentDayTime()
{
    if (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        return gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();
    return 0.0f;
}

static __forceinline void RecordSubstance(UHumanoidComponent* owner, UAbsorbedSubstance* element,
                                          AActiveSubstance* drug, AActiveSubstance* factors, float mass)
{
    UAbsorbedSubstance* taken = element;
    taken->takenTime = CurrentDayTime();
    taken->drugPointer = drug;
    UEB_BaseFactors* base = factors->BaseFactors;
    taken->takenMass = mass;
    CopyBase(taken, base);
    CopyHealth(taken, factors->BodyFastImpact);
    CopySpirit(taken, factors->SpiritFastImpact);
    CopyPerception(taken, factors->PerceptionFastImpact);
    CopyBrain(taken, factors->BrainFuncsFastImpact);
    CopyPhysical(taken, factors->PhysicalFastImpact);
    int32 id;
    AddAbsorbedSubstance((uint8*)owner + 0x120, &id, &element, nullptr); // unnamed set of taken substances
}

void UHumanoidComponent::NoticeDrugTook(AActiveSubstance* drug, AActiveSubstance* factors, float mass)
{
    UAbsorbedSubstance* taken = NewSub<UAbsorbedSubstance>(this, L"DrugTaken", UAbsorbedSubstance_StaticClass);
    RecordSubstance(this, taken, drug, factors, mass);
}
