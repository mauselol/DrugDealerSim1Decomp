// address: 0x140490670
// name: UAbsorbedSubstanceComp::StoreSaveData
// attempt: 1772 of 1850 bytes right, 457 of 482 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void TArrayFloatResizeGrow(void* arr, int32 prevNum);

static __forceinline void EnsureSize(TArray<float>* saveData, int32 needed)
{
    int32 num = saveData->Num;
    if (num < needed)
    {
        for (int32 i = num; i < needed; ++i)
        {
            int32 index = saveData->Num++;
            if (saveData->Num > saveData->Max)
                TArrayFloatResizeGrow(saveData, index);
            saveData->Data[index] = 0.0f;
        }
    }
}

void UAbsorbedSubstanceComp::StoreSaveData(TArray<float>* saveData, int32 start)
{
    EnsureSize(saveData, start + 0x87);

    saveData->Data[start] = takenTime;
    saveData->Data[start + 1] = tempCheckTime;
    saveData->Data[start + 2] = takenMass;
    saveData->Data[start + 3] = takeAddictedLevel;
    saveData->Data[start + 4] = takeAddictedFactor;
    saveData->Data[start + 5] = takeToleranceLevel;
    saveData->Data[start + 6] = takeToleranceFactor;
    saveData->Data[start + 7] = calcRateAbsorption;
    saveData->Data[start + 8] = calcRateDecomposition;
    saveData->Data[start + 9] = calcRateExcretion;
    saveData->Data[start + 10] = calcPower;
    saveData->Data[start + 11] = MassToPowerFactor;
    saveData->Data[start + 12] = (float)SAEMajorVersion;
    saveData->Data[start + 13] = (float)SAESubVersion;
    if (stillEffective == true)
        saveData->Data[start + 14] = 1.0f;
    else
        saveData->Data[start + 14] = 0.0f;
    if (injectionCalculated == true)
        saveData->Data[start + 15] = 1.0f;
    else
        saveData->Data[start + 15] = 0.0f;
    saveData->Data[start + 16] = (float)substanceIndex;

    UEB_BaseFactors* base = takenBase;
    int32 baseOff = start + 0x1e;
    EnsureSize(saveData, base->saveInnerPropertiesCount + baseOff);
    saveData->Data[baseOff] = base->Strength;
    saveData->Data[baseOff + 1] = base->purity;
    saveData->Data[baseOff + 2] = base->Quality;
    saveData->Data[baseOff + 3] = base->addictiveness;
    saveData->Data[baseOff + 4] = base->toleranceFactor;
    saveData->Data[baseOff + 5] = base->effectsEffectivnessFactor;
    saveData->Data[baseOff + 6] = base->rateAbsorption;
    saveData->Data[baseOff + 7] = base->rateDecomposition;
    saveData->Data[baseOff + 8] = base->rateExcretion;
    saveData->Data[baseOff + 9] = base->junkieHunger;

    UEB_BodyHealth* health = takenHealth;
    int32 healthOff = start + 0x32;
    EnsureSize(saveData, health->saveInnerPropertiesCount + healthOff);
    saveData->Data[healthOff] = health->nervousSystem;
    saveData->Data[healthOff + 1] = health->digestiveSystem;
    saveData->Data[healthOff + 2] = health->urinaryTract;
    saveData->Data[healthOff + 3] = health->liver;
    saveData->Data[healthOff + 4] = health->kidneys;
    saveData->Data[healthOff + 5] = health->circulatory;
    saveData->Data[healthOff + 6] = health->respiratory;
    saveData->Data[healthOff + 7] = health->heart;

    UEB_Spirit* spirit = takenSpirit;
    int32 spiritOff = start + 0x46;
    EnsureSize(saveData, spirit->saveInnerPropertiesCount + spiritOff);
    saveData->Data[spiritOff] = spirit->Afraid;
    saveData->Data[spiritOff + 1] = spirit->Agrresive;
    saveData->Data[spiritOff + 2] = spirit->Sad;
    saveData->Data[spiritOff + 3] = spirit->Happy;
    saveData->Data[spiritOff + 4] = spirit->Calm;
    saveData->Data[spiritOff + 5] = spirit->Enraged;

    UEB_Perception* perception = takenPerception;
    int32 percOff = start + 0x50;
    EnsureSize(saveData, perception->saveInnerPropertiesCount + percOff);
    saveData->Data[percOff] = perception->soundHal;
    saveData->Data[percOff + 1] = perception->VoiceHal;
    saveData->Data[percOff + 2] = perception->Scotomas;
    saveData->Data[percOff + 3] = perception->ColorTrans;
    saveData->Data[percOff + 4] = perception->SizeTrans;
    saveData->Data[percOff + 5] = perception->Contours;
    saveData->Data[percOff + 6] = perception->ImgCreation;
    saveData->Data[percOff + 7] = perception->SelfHearthHear;
    saveData->Data[percOff + 8] = perception->TimeMultiplier;
    saveData->Data[percOff + 9] = perception->FOVMultiplier;
    saveData->Data[percOff + 10] = perception->THC;
    saveData->Data[percOff + 11] = perception->THCSativa;
    saveData->Data[percOff + 12] = perception->Amfetamina;
    saveData->Data[percOff + 13] = perception->Metaamfetamina;
    saveData->Data[percOff + 14] = perception->MDMA;
    saveData->Data[percOff + 15] = perception->Ergolina;
    saveData->Data[percOff + 16] = perception->Tryptamina;
    saveData->Data[percOff + 17] = perception->Psylocybina;
    saveData->Data[percOff + 18] = perception->Alkaloid;
    saveData->Data[percOff + 19] = perception->Diamorfina;
    saveData->Data[percOff + 20] = perception->Piperydyna;

    UEB_BrainFunctions* brain = takenBrainFuncs;
    int32 brainOff = start + 0x69;
    EnsureSize(saveData, brain->saveInnerPropertiesCount + brainOff);
    saveData->Data[brainOff] = brain->Mathematics;
    saveData->Data[brainOff + 1] = brain->Navigation;
    saveData->Data[brainOff + 2] = brain->Observation;
    saveData->Data[brainOff + 3] = brain->Communication;

    int64 physOff = start + 0x7d;
    UEB_Physical* physical = takenPhysical;
    EnsureSize(saveData, physical->saveInnerPropertiesCount + (int32)physOff);
    saveData->Data[physOff] = physical->MovementSpeed;
    saveData->Data[physOff + 1] = physical->staminaMultiplier;
    saveData->Data[physOff + 2] = physical->MovementCoordination;
    saveData->Data[physOff + 3] = physical->IrisDisfunction;
    saveData->Data[physOff + 4] = physical->Seizures;
}
