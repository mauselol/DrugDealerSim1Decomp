// address: 0x14048c6a0
// name: UAbsorbedSubstanceComp::RestoreFromData
// attempt: 400 of 1923 bytes right, 175 of 456 instructions match
// uses: TArrayFloatResizeTo = 0x140328650
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
#include "types/UAbsorbedSubstanceComp.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void TArrayFloatResizeTo(void* arr, int32 newMax, int32 slack);
void FMemoryFree(void* ptr);
void* FMemoryMove(void* dst, const void* src, uint64 size);

struct FFloatArrayCopy
{
    float* Data;
    int32 Num;
    int32 Max;
};

static __forceinline void CopyFloatArray(FFloatArrayCopy& dst, float*& copyData, TArray<float>* src)
{
    int32 num = src->Num;
    float* srcData = src->Data;
    dst.Data = nullptr;
    dst.Num = num;
    copyData = nullptr;
    if (num != 0)
    {
        TArrayFloatResizeTo(&dst, num, 0);
        FMemoryMove(dst.Data, srcData, (int64)num * 4);
        copyData = dst.Data;
    }
}

void UAbsorbedSubstanceComp::RestoreFromData(TArray<float>* data, int32 start)
{
    if (data->Num >= start + 0x87)
    {
        takenTime = data->Data[start];
        tempCheckTime = data->Data[start + 1];
        takenMass = data->Data[start + 2];
        takeAddictedLevel = data->Data[start + 3];
        takeAddictedFactor = data->Data[start + 4];
        takeToleranceLevel = data->Data[start + 5];
        takeToleranceFactor = data->Data[start + 6];
        calcRateAbsorption = data->Data[start + 7];
        calcRateDecomposition = data->Data[start + 8];
        calcRateExcretion = data->Data[start + 9];
        calcPower = data->Data[start + 10];
        MassToPowerFactor = data->Data[start + 11];
        SAEMajorVersion = (int32)data->Data[start + 12];
        SAESubVersion = (int32)data->Data[start + 13];
        stillEffective = (data->Data[start + 14] == 1.0f);
        injectionCalculated = (data->Data[start + 15] == 1.0f);
        substanceIndex = (int32)data->Data[start + 16];

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_BaseFactors* base = takenBase;
            int32 baseOff = start + 0x1e;
            if (copy.Num >= start + 0x1e + base->saveInnerPropertiesCount)
            {
                base->Strength = copyData[baseOff];
                base->purity = copyData[baseOff + 1];
                base->Quality = copyData[baseOff + 2];
                base->addictiveness = copyData[baseOff + 3];
                base->toleranceFactor = copyData[baseOff + 4];
                base->effectsEffectivnessFactor = copyData[baseOff + 5];
                base->rateAbsorption = copyData[baseOff + 6];
                base->rateDecomposition = copyData[baseOff + 7];
                base->rateExcretion = copyData[baseOff + 8];
                base->junkieHunger = copyData[baseOff + 9];
            }
            if (copyData)
                FMemoryFree(copyData);
        }

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_BodyHealth* health = takenHealth;
            int32 healthOff = start + 0x32;
            if (copy.Num >= health->saveInnerPropertiesCount + healthOff)
            {
                health->nervousSystem = copyData[healthOff];
                health->digestiveSystem = copyData[healthOff + 1];
                health->urinaryTract = copyData[healthOff + 2];
                health->liver = copyData[healthOff + 3];
                health->kidneys = copyData[healthOff + 4];
                health->circulatory = copyData[healthOff + 5];
                health->respiratory = copyData[healthOff + 6];
                health->heart = copyData[healthOff + 7];
            }
            if (copyData)
                FMemoryFree(copyData);
        }

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_Spirit* spirit = takenSpirit;
            int32 spiritOff = start + 0x46;
            if (copy.Num >= spirit->saveInnerPropertiesCount + spiritOff)
            {
                spirit->Afraid = copyData[spiritOff];
                spirit->Agrresive = copyData[spiritOff + 1];
                spirit->Sad = copyData[spiritOff + 2];
                spirit->Happy = copyData[spiritOff + 3];
                spirit->Calm = copyData[spiritOff + 4];
                spirit->Enraged = copyData[spiritOff + 5];
            }
            if (copyData)
                FMemoryFree(copyData);
        }

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_Perception* perception = takenPerception;
            int32 percOff = start + 0x50;
            if (copy.Num >= percOff + perception->saveInnerPropertiesCount)
            {
                perception->soundHal = copyData[percOff];
                perception->VoiceHal = copyData[percOff + 1];
                perception->Scotomas = copyData[percOff + 2];
                perception->ColorTrans = copyData[percOff + 3];
                perception->SizeTrans = copyData[percOff + 4];
                perception->Contours = copyData[percOff + 5];
                perception->ImgCreation = copyData[percOff + 6];
                perception->SelfHearthHear = copyData[percOff + 7];
                perception->TimeMultiplier = copyData[percOff + 8];
                perception->FOVMultiplier = copyData[percOff + 9];
                perception->THC = copyData[percOff + 10];
                perception->THCSativa = copyData[percOff + 11];
                perception->Amfetamina = copyData[percOff + 12];
                perception->Metaamfetamina = copyData[percOff + 13];
                perception->MDMA = copyData[percOff + 14];
                perception->Ergolina = copyData[percOff + 15];
                perception->Tryptamina = copyData[percOff + 16];
                perception->Psylocybina = copyData[percOff + 17];
                perception->Alkaloid = copyData[percOff + 18];
                perception->Diamorfina = copyData[percOff + 19];
                perception->Piperydyna = copyData[percOff + 20];
            }
            if (copyData)
                FMemoryFree(copyData);
        }

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_BrainFunctions* brain = takenBrainFuncs;
            int32 brainOff = start + 0x69;
            if (copy.Num >= brain->saveInnerPropertiesCount + brainOff)
            {
                brain->Mathematics = copyData[brainOff];
                brain->Navigation = copyData[brainOff + 1];
                brain->Observation = copyData[brainOff + 2];
                brain->Communication = copyData[brainOff + 3];
            }
            if (copyData)
                FMemoryFree(copyData);
        }

        {
            FFloatArrayCopy copy;
            float* copyData;
            CopyFloatArray(copy, copyData, data);
            UEB_Physical* physical = takenPhysical;
            int32 physOff = start + 0x7d;
            if (copy.Num >= physical->saveInnerPropertiesCount + physOff)
            {
                physical->MovementSpeed = copyData[physOff];
                physical->staminaMultiplier = copyData[physOff + 1];
                physical->MovementCoordination = copyData[physOff + 2];
                physical->IrisDisfunction = copyData[physOff + 3];
                physical->Seizures = copyData[physOff + 4];
            }
            if (copyData)
                FMemoryFree(copyData);
        }
    }

    if (data->Data)
        FMemoryFree(data->Data);
}
