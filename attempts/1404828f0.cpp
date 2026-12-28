// address: 0x1404828f0
// name: AHumanoidActor::NoticeDrugTook
// attempt: 485 of 2075 bytes right, 348 of 425 instructions match
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: AddInBodySubstance = 0x14045abd0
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
// uses: NewGuid = 0x1405989c0
// uses: FGuid::ToString = 0x1405a4ae0
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: StaticConstructObject_Internal = 0x1407462c0
// uses: gNextSingleton = 0x142dab208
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
public:
    FString ToString(int32 format) const;
};
FGuid NewGuid();
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                      uint32 internalFlags, void* templateObj, bool copyTransients,
                                      void* instanceGraph, bool assumeTemplateIsArchetype);

struct FSetElementId { int32 Index; };
FSetElementId* AddInBodySubstance(void* set, FSetElementId* id, UAbsorbedSubstanceComp* const* item, bool* alreadyPresent);
struct FEffectElement {
    ATriggeredDrugEffect* Effect;
    int32 HashNextId, HashIndex;
};
struct FAllocationFlags {
    uint32 InlineWords[4];
    uint32* Data;
    int32 Num, Max;
};
struct FTriggeredEffectSet {
    TArray<FEffectElement> Elements;
    FAllocationFlags Flags;
    int32 FirstFreeIndex, NumFreeIndices;
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};
void ResizeSetElements(TArray<FEffectElement>* elements, int32 size);
void ResizeBitArray(FAllocationFlags* flags, int32 size);

static inline void ReleaseEffects(FTriggeredEffectSet& effects)
{
    effects.HashSize = 0;
    if (effects.Hash)
        FMemoryFree(effects.Hash);
    effects.Elements.Num = 0;
    if (effects.Elements.Max)
        ResizeSetElements(&effects.Elements, 0);
    effects.FirstFreeIndex = -1;
    effects.NumFreeIndices = 0;
    effects.Flags.Num = 0;
    if (effects.Flags.Max)
    {
        effects.Flags.Max = 0;
        ResizeBitArray(&effects.Flags, 0);
    }
    if (effects.Flags.Data)
        FMemoryFree(effects.Flags.Data);
    if (effects.Elements.Data)
        FMemoryFree(effects.Elements.Data);
}

static inline FName NameFromString(const FString& text)
{
    FName name;
    FNameConstruct(&name, text.Text.Num ? text.Text.Data : L"", 1);
    return name;
}

static inline FName UniqueName()
{
    FString text = NewGuid().ToString(0);
    FName name = NameFromString(text);
    if (text.Text.Data)
        FMemoryFree(text.Text.Data);
    return name;
}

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
static inline void EnsureFactors(T*& dest, UAbsorbedSubstanceComp* taken, const wchar_t* label, void* (*staticClass)())
{
    if (!dest)
    {
        void* outer = taken->outerPrivate;
        FName name;
        dest = static_cast<T*>(NewObject(outer, *FNameConstruct(&name, label, 1), staticClass));
    }
}

static inline float CurrentDayTime()
{
    if (gNextSingleton->worldAssigned == 1 && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        return gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();
    return 0.0f;
}

static inline void DeepCopyBaseF(UAbsorbedSubstanceComp* taken, UEB_BaseFactors* base)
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

static inline void DeepCopyHealth(UAbsorbedSubstanceComp* taken, UEB_BodyHealth* health)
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

static inline void DeepCopySpirit(UAbsorbedSubstanceComp* taken, UEB_Spirit* spirit)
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

static inline void DeepCopyPerception(UAbsorbedSubstanceComp* taken, UEB_Perception* perception)
{
    EnsureFactors(taken->takenPerception, taken, L"TempPerceptionFactors", EB_Perception_StaticClass);
    CopyPerceptionFields(&taken->takenPerception, perception);
}

static inline void DeepCopyBrainFuncs(UAbsorbedSubstanceComp* taken, UEB_BrainFunctions* brain)
{
    EnsureFactors(taken->takenBrainFuncs, taken, L"TempBrainFuncsFactors", EB_BrainFuncs_StaticClass);
    taken->takenBrainFuncs->innerType = brain->innerType;
    taken->takenBrainFuncs->Mathematics = brain->Mathematics;
    taken->takenBrainFuncs->Navigation = brain->Navigation;
    taken->takenBrainFuncs->Observation = brain->Observation;
    taken->takenBrainFuncs->Communication = brain->Communication;
}

static inline void DeepCopyPhysical(UAbsorbedSubstanceComp* taken, UEB_Physical* physical)
{
    EnsureFactors(taken->takenPhysical, taken, L"TempPhysicalFactors", EB_Physical_StaticClass);
    taken->takenPhysical->innerType = physical->innerType;
    taken->takenPhysical->MovementSpeed = physical->MovementSpeed;
    taken->takenPhysical->staminaMultiplier = physical->staminaMultiplier;
    taken->takenPhysical->MovementCoordination = physical->MovementCoordination;
    taken->takenPhysical->IrisDisfunction = physical->IrisDisfunction;
    taken->takenPhysical->Seizures = physical->Seizures;
}

static inline void AddDose(void* set, UAbsorbedSubstanceComp* item)
{
    FSetElementId id;
    AddInBodySubstance(set, &id, &item, nullptr);
}

static inline void CheckTriggers(AHumanoidActor* actor, ATriggeredDrugEffect* effect)
{
    FTriggeredEffectSet effects;
    effects.Elements.Data = nullptr;
    effects.Elements.Num = effects.Elements.Max = 0;
    effects.Flags.Data = nullptr;
    effects.Flags.Num = effects.Flags.Max = 0;
    effects.FirstFreeIndex = -1;
    effects.NumFreeIndices = 0;
    effects.Hash = nullptr;
    effects.HashSize = 0;
    actor->SAEptr->GetTriggeredEffectsByIndex(effect->substanceIndexTriggering, effects);
    actor->SAEptr->CheckEffectTriggers(effects, effect->substanceIndexTriggering);
    ReleaseEffects(effects);
}

void AHumanoidActor::NoticeDrugTook(ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass)
{
    checkValue = 3;
    auto taken = static_cast<UAbsorbedSubstanceComp*>(NewObject(this, UniqueName(), AbsorbedSubstanceComp_StaticClass));
    taken->takenTime = CurrentDayTime();
    taken->takenMass = mass;
    taken->drugPointer = SAEptr->GetSubstanceByIndex(effect->substanceIndexTriggering);
    taken->substanceIndex = effect->substanceIndexTriggering;
    taken->stillEffective = true;
    DeepCopyBaseF(taken, substance->BaseFactors);
    DeepCopyHealth(taken, substance->BodyFastImpact);
    DeepCopySpirit(taken, substance->SpiritFastImpact);
    DeepCopyPerception(taken, substance->PerceptionFastImpact);
    DeepCopyBrainFuncs(taken, substance->BrainFuncsFastImpact);
    DeepCopyPhysical(taken, substance->PhysicalFastImpact);
    taken->SAEMajorVersion = SAEptr->MajorVersion;
    taken->SAESubVersion = SAEptr->SubVersion;
    taken->CalcInjection(this, taken->takenTime);
    AddDose(inBodySubstances_raw, taken);
    CheckTriggers(this, effect);
}
