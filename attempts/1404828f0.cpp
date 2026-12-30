// address: 0x1404828f0
// name: AHumanoidActor::NoticeDrugTook
// attempt: 2027 of 2075 bytes right, 421 of 425 instructions match
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_14045abd0 = 0x14045abd0
// uses: UAbsorbedSubstanceComp::CalcInjection = 0x14046cd50
// uses: CopyPerceptionFields = 0x140473e40
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
// uses: ASubstancesAndEffects::CheckEffectTriggers = 0x140485000
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: AbsorbedSubstanceComp_StaticClass = 0x14049abb0
// uses: EB_BaseFactors_StaticClass = 0x1404a1330
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: FMemoryFree = 0x1404ec100
// uses: FGuid_NewGuid = 0x1405989c0
// uses: FGuid_ToString = 0x1405a4ae0
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: gNextSingleton = 0x142dab208
#include "types/FTriggeredEffectSet.h"
#include "types/AHumanoidActor.h"
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/AActiveSubstance.h"
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"
#include "types/ATimeProfile.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"

extern UNextSingleton* gNextSingleton;
void* AbsorbedSubstanceComp_StaticClass();
void* EB_BaseFactors_StaticClass();
void* EB_BodyHealth_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Perception_StaticClass();
void* EB_Physical_StaticClass();
void* EB_Spirit_StaticClass();
void CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source);
void FMemoryFree(void* ptr);
class FGuid {
    uint32 A, B, C, D;
};
FGuid* FGuid_NewGuid(FGuid* outGuid);
FString* FGuid_ToString(const FGuid* guid, FString* outStr, int32 format);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                      uint32 internalFlags, void* templateObj, bool copyTransients,
                                      void* instanceGraph, bool assumeTemplateIsArchetype);

struct FSet;
void Unknown_14045abd0(FSet* set, int32* outId, const void* element, bool* alreadyInSet);
void ResizeSetElements(void* elements, int32 size);
void ResizeBitArray(FAllocationBits* flags, int32 size);

static inline void ReleaseEffects(FTriggeredEffectSet& effects)
{
    effects.HashSize = 0;
    if (effects.Hash.Secondary)
        FMemoryFree(effects.Hash.Secondary);
    effects.Sparse.Elements.Num = 0;
    if (effects.Sparse.Elements.Max)
        ResizeSetElements(&effects.Sparse.Elements, 0);
    effects.Sparse.FirstFreeIndex = -1;
    effects.Sparse.NumFreeIndices = 0;
    effects.Sparse.Flags.NumBits = 0;
    if (effects.Sparse.Flags.MaxBits)
    {
        effects.Sparse.Flags.MaxBits = 0;
        ResizeBitArray(&effects.Sparse.Flags, 0);
    }
    if (effects.Sparse.Flags.SecondaryData)
        FMemoryFree(effects.Sparse.Flags.SecondaryData);
    if (effects.Sparse.Elements.Data)
        FMemoryFree(effects.Sparse.Elements.Data);
}

static inline void MakeUniqueName(FName& name)
{
    FGuid guid;
    FGuid* generated = FGuid_NewGuid(&guid);
    FString text;
    FGuid_ToString(generated, &text, 0);
    FNameConstruct(&name, text.Text.Num ? text.Text.Data : L"", 1);
    if (text.Text.Data)
        FMemoryFree(text.Text.Data);
}

static __forceinline void* NewObject(void* outer, FName name, void* (*staticClass)())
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
static __forceinline void EnsureFactors(T*& dest, UAbsorbedSubstanceComp* taken, const wchar_t* label, void* (*staticClass)())
{
    if (dest) return;
    void* outer = taken->outerPrivate;
    FName name;
    dest = static_cast<T*>(NewObject(outer, *FNameConstruct(&name, label, 1), staticClass));
}

static inline float CurrentDayTime(AWorldTimeAndConditions* worldTime)
{
    if (worldTime && worldTime->timeProfileInstance)
        return worldTime->timeProfileInstance->dayFloatResult();
    return 0.0f;
}

static __forceinline void DeepCopyBaseF(UAbsorbedSubstanceComp* taken, UEB_BaseFactors* base)
{
    EnsureFactors(taken->takenBase, taken, L"TempBaseFactors", EB_BaseFactors_StaticClass);
    taken->takenBase->Strength = base->Strength;
    taken->takenBase->purity = base->purity;
    taken->takenBase->Quality = base->Quality;
    taken->takenBase->addictiveness = base->addictiveness;
    taken->takenBase->toleranceFactor = base->toleranceFactor;
    taken->takenBase->effectsEffectivnessFactor = base->effectsEffectivnessFactor;
    taken->takenBase->rateAbsorption = base->rateAbsorption;
    taken->takenBase->rateDecomposition = base->rateDecomposition;
    taken->takenBase->rateExcretion = base->rateExcretion;
    taken->takenBase->junkieHunger = base->junkieHunger;
}

static __forceinline void DeepCopyHealth(UAbsorbedSubstanceComp* taken, UEB_BodyHealth* health)
{
    EnsureFactors(taken->takenHealth, taken, L"TempHealthFactors", EB_BodyHealth_StaticClass);
    taken->takenHealth->innerType = health->innerType;
    taken->takenHealth->nervousSystem = health->nervousSystem;
    taken->takenHealth->digestiveSystem = health->digestiveSystem;
    taken->takenHealth->urinaryTract = health->urinaryTract;
    taken->takenHealth->liver = health->liver;
    taken->takenHealth->kidneys = health->kidneys;
    taken->takenHealth->circulatory = health->circulatory;
    taken->takenHealth->respiratory = health->respiratory;
    taken->takenHealth->heart = health->heart;
}

static __forceinline void DeepCopySpirit(UAbsorbedSubstanceComp* taken, UEB_Spirit* spirit)
{
    EnsureFactors(taken->takenSpirit, taken, L"TempSpiritFactors", EB_Spirit_StaticClass);
    taken->takenSpirit->innerType = spirit->innerType;
    taken->takenSpirit->Afraid = spirit->Afraid;
    taken->takenSpirit->Agrresive = spirit->Agrresive;
    taken->takenSpirit->Sad = spirit->Sad;
    taken->takenSpirit->Happy = spirit->Happy;
    taken->takenSpirit->Calm = spirit->Calm;
    taken->takenSpirit->Enraged = spirit->Enraged;
}

static __forceinline void DeepCopyPerception(UAbsorbedSubstanceComp* taken, UEB_Perception* perception)
{
    EnsureFactors(taken->takenPerception, taken, L"TempPerceptionFactors", EB_Perception_StaticClass);
    CopyPerceptionFields(&taken->takenPerception, perception);
}

static __forceinline void DeepCopyBrainFuncs(UAbsorbedSubstanceComp* taken, UEB_BrainFunctions* brain)
{
    EnsureFactors(taken->takenBrainFuncs, taken, L"TempBrainFuncsFactors", EB_BrainFuncs_StaticClass);
    taken->takenBrainFuncs->innerType = brain->innerType;
    taken->takenBrainFuncs->Mathematics = brain->Mathematics;
    taken->takenBrainFuncs->Navigation = brain->Navigation;
    taken->takenBrainFuncs->Observation = brain->Observation;
    taken->takenBrainFuncs->Communication = brain->Communication;
}

static __forceinline void DeepCopyPhysical(UAbsorbedSubstanceComp* taken, UEB_Physical* physical)
{
    EnsureFactors(taken->takenPhysical, taken, L"TempPhysicalFactors", EB_Physical_StaticClass);
    taken->takenPhysical->innerType = physical->innerType;
    taken->takenPhysical->MovementSpeed = physical->MovementSpeed;
    taken->takenPhysical->staminaMultiplier = physical->staminaMultiplier;
    taken->takenPhysical->MovementCoordination = physical->MovementCoordination;
    taken->takenPhysical->IrisDisfunction = physical->IrisDisfunction;
    taken->takenPhysical->Seizures = physical->Seizures;
}

static inline void AddDose(void* set, UAbsorbedSubstanceComp* const& item)
{
    int32 id;
    Unknown_14045abd0(static_cast<FSet*>(set), &id, &item, nullptr);
}

static inline void CheckTriggers(AHumanoidActor* actor, ATriggeredDrugEffect* effect)
{
    FTriggeredEffectSet effects;
    effects.Sparse.Elements.Data = nullptr;
    effects.Sparse.Elements.Num = effects.Sparse.Elements.Max = 0;
    effects.Sparse.Flags.SecondaryData = nullptr;
    effects.Sparse.Flags.NumBits = effects.Sparse.Flags.MaxBits = 0;
    effects.Sparse.FirstFreeIndex = -1;
    effects.Sparse.NumFreeIndices = 0;
    effects.Hash.Secondary = nullptr;
    effects.HashSize = 0;
    actor->SAEptr->GetTriggeredEffectsByIndex(effect->substanceIndexTriggering, effects);
    actor->SAEptr->CheckEffectTriggers(effects, effect->substanceIndexTriggering);
    ReleaseEffects(effects);
}

static __forceinline void InitializeDose(AHumanoidActor* actor, UAbsorbedSubstanceComp* taken,
                                         ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass,
                                         AWorldTimeAndConditions* worldTime)
{
    taken->takenTime = CurrentDayTime(worldTime);
    taken->takenMass = mass;
    taken->drugPointer = actor->SAEptr->GetSubstanceByIndex(effect->substanceIndexTriggering);
    taken->substanceIndex = effect->substanceIndexTriggering;
    taken->stillEffective = true;
    DeepCopyBaseF(taken, substance->BaseFactors);
    DeepCopyHealth(taken, substance->BodyFastImpact);
    DeepCopySpirit(taken, substance->SpiritFastImpact);
    DeepCopyPerception(taken, substance->PerceptionFastImpact);
    DeepCopyBrainFuncs(taken, substance->BrainFuncsFastImpact);
    DeepCopyPhysical(taken, substance->PhysicalFastImpact);
    taken->SAEMajorVersion = actor->SAEptr->MajorVersion;
    taken->SAESubVersion = actor->SAEptr->SubVersion;
    taken->CalcInjection(actor, taken->takenTime);
}

static __forceinline void RecordSubstance(AHumanoidActor* actor, UAbsorbedSubstanceComp* element,
                                         ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass,
                                         bool worldAssigned)
{
    InitializeDose(actor, element, effect, substance, mass, worldAssigned ? gNextSingleton->WTAC : nullptr);
    AddDose(actor->inBodySubstances_raw, element);
}

void AHumanoidActor::NoticeDrugTook(ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass)
{
    checkValue = 3;
    FName name;
    MakeUniqueName(name);
    auto taken = static_cast<UAbsorbedSubstanceComp*>(NewObject(this, name, AbsorbedSubstanceComp_StaticClass));
    const bool worldAssigned = gNextSingleton->worldAssigned == true;
    RecordSubstance(this, taken, effect, substance, mass, worldAssigned);
    CheckTriggers(this, effect);
}
