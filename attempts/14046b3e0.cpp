// address: 0x14046b3e0
// name: AHumanoidActor::CalcSubstanceFactors
// attempt: 252 of 4043 bytes right, 166 of 783 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_14045b930 = 0x14045b930
// uses: Unknown_14046fa60 = 0x14046fa60
// uses: ClampPerceptionValues = 0x14046fd30
// uses: Unknown_140470470 = 0x140470470
// uses: CopyPerceptionFields = 0x140473e40
// uses: AHumanoidActor::GetAddictionDataFactor = 0x1404754d0
// uses: UAbsorbedSubstanceComp::GetDecompositedAmount = 0x140477bf0
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
// uses: UAbsorbedSubstanceComp::InitFactorHandler = 0x14047c400
// uses: Unknown_14047ec30 = 0x14047ec30
// uses: Unknown_14047eec0 = 0x14047eec0
// uses: Unknown_14047f3a0 = 0x14047f3a0
// uses: Unknown_14047fff0 = 0x14047fff0
// uses: Unknown_140480330 = 0x140480330
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: InverseLerp = 0x140499230
// uses: gNextSingleton = 0x142dab208
#include "types/FSetBitIterator.h"
#include "types/AHumanoidActor.h"
#include "types/UAbsorbedSubstanceComp.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include <intrin.h>

extern UNextSingleton* gNextSingleton;
void FindFirstSetBit(FSetBitIterator* it);
void ResizeSetElements(void* elements, int32 newMax);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
float InverseLerp(float from, float to, float value, bool unbound);
void Unknown_14045b930(void* map, int32* outId, const void* pair, bool* alreadyInSet);
void Unknown_14047eec0(UEB_BodyHealth** target, UEB_BodyHealth* source, ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_140480330(UEB_Spirit** target, UEB_Spirit* source, ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047f3a0(UEB_Perception** target, UEB_Perception* source, ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047ec30(UEB_BrainFunctions** target, UEB_BrainFunctions* source, ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047fff0(UEB_Physical** target, UEB_Physical* source, ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14046fa60(UEB_BodyHealth** out, ASubstancesAndEffects* sae);
void Unknown_140470470(UEB_Spirit** spirit, ASubstancesAndEffects* sae);
void ClampPerceptionValues(UEB_Perception** target, ASubstancesAndEffects* sae);
void CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source);

namespace
{
struct FIntFloatMap
{
    struct FElement
    {
        int32 Key;
        float Value;
        int32 HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;

    __forceinline int32* GetHash()
    {
        uint64 a = (uint64)SecondaryHash;
        return (int32*)(a | (-(int64)!a & (uint64)&InlineHash));
    }

    __forceinline float* Find(int32 key)
    {
        if (Elements.Num - NumFreeIndices)
        {
            for (int32 id = GetHash()[key & ((int64)HashSize - 1)]; id != -1;
                 id = Elements.Data[id].HashNextId)
            {
                if (Elements.Data[id].Key == key)
                    return &Elements.Data[id].Value;
            }
        }
        return nullptr;
    }

    __forceinline void Empty()
    {
        Elements.Num = 0;
        if (Elements.Max != 0)
            ResizeSetElements(this, 0);
        FirstFreeIndex = -1;
        NumFreeIndices = 0;
        AllocationFlags.NumBits = 0;
        if (AllocationFlags.MaxBits != 0)
        {
            AllocationFlags.MaxBits = 0;
            ResizeBitArray(&AllocationFlags, 0);
        }
        for (int32 i = 0; i < HashSize; ++i)
            GetHash()[i & (HashSize - 1)] = -1;
    }
};

struct FCompSet
{
    struct FElement
    {
        UAbsorbedSubstanceComp* Comp;
        int32 HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;
};

static __forceinline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = (const uint32*)((uint64)flags.SecondaryData | (-(int64)!flags.SecondaryData & (uint64)flags.InlineData));
    int32 num = flags.NumBits;
    int32 lastWord = (num - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = num;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

static __forceinline void ClampFloatMin(float& val, float minVal)
{
    if (minVal > val)
        val = minVal;
}

static __forceinline void ClampFloatMax(float& val, float maxVal)
{
    if (maxVal < val)
        val = maxVal;
}
}

void AHumanoidActor::CalcSubstanceFactors(float deltaTime)
{
    FIntFloatMap& concMap = *reinterpret_cast<FIntFloatMap*>(curConcetrations_raw);
    concMap.Empty();

    tempCalcFactors->InitFactorHandler();

    float currentDay = 0.0f;
    if (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        currentDay = gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();

    float deltaHours = deltaTime * 0.000277777785f;
    FCompSet& comps = *reinterpret_cast<FCompSet*>(inBodySubstances_raw);
    InBodySubsCount = comps.Elements.Num - comps.NumFreeIndices;
    if (InBodySubsCount >= 1)
    {
        FSetBitIterator it = MakeBitIterator(comps.AllocationFlags, 0);
        FSetBitIterator endIt = MakeBitIterator(comps.AllocationFlags, comps.AllocationFlags.NumBits);
        while (it.CurrentBitIndex != endIt.CurrentBitIndex || it.Array != endIt.Array)
        {
            UAbsorbedSubstanceComp* comp = comps.Elements.Data[it.CurrentBitIndex].Comp;
            if (comp && comp->stillEffective == true)
            {
                float dur = (comp->calcRateDecomposition + comp->calcRateAbsorption + comp->calcRateExcretion) * 0.0416666679f;
                comp->tempCheckTime = dur;
                float endTime = dur + comp->takenTime;
                if (endTime < currentDay)
                {
                    comp->stillEffective = false;
                }
                else
                {
                    float decomp = comp->GetDecompositedAmount(currentDay);
                    float excreted = 0.0f;
                    if (currentDay >= comp->takenTime)
                    {
                        if (currentDay >= endTime)
                        {
                            excreted = comp->takenMass;
                        }
                        else
                        {
                            float r = comp->GetDecompositedAmount(currentDay) / comp->takenMass;
                            float t;
                            if (comp->takenTime > endTime)
                                t = 1.0f - InverseLerp(endTime, comp->takenTime, currentDay, false);
                            else if (currentDay > comp->takenTime)
                                t = (currentDay - comp->takenTime) / dur;
                            else
                                t = 0.0f;
                            excreted = comp->takenMass * t * r;
                        }
                    }

                    float power = (decomp - excreted) * comp->MassToPowerFactor;
                    if (power <= 0.0f)
                    {
                        float checkEnd = (comp->calcRateDecomposition + comp->calcRateAbsorption + comp->calcRateExcretion) * 0.0416666679f + comp->takenTime;
                        if (checkEnd < currentDay)
                            comp->stillEffective = false;
                    }
                    else
                    {
                        float effFactor = (1.0f - comp->takeToleranceFactor) * power;
                        if (effFactor > 0.0f)
                        {
                            Unknown_14047eec0(&tempCalcFactors->takenHealth, comp->takenHealth, SAEptr, effFactor, false);
                            Unknown_140480330(&tempCalcFactors->takenSpirit, comp->takenSpirit, SAEptr, effFactor, false);
                            Unknown_14047f3a0(&tempCalcFactors->takenPerception, comp->takenPerception, SAEptr, effFactor, false);
                            Unknown_14047ec30(&tempCalcFactors->takenBrainFuncs, comp->takenBrainFuncs, SAEptr, effFactor, false);
                            Unknown_14047fff0(&tempCalcFactors->takenPhysical, comp->takenPhysical, SAEptr, effFactor, false);
                        }

                        float* found = concMap.Find(comp->substanceIndex);
                        if (found)
                        {
                            *found += power;
                        }
                        else
                        {
                            struct { const int32* Key; const float* Value; } pair = { &comp->substanceIndex, &power };
                            int32 id;
                            Unknown_14045b930(&concMap, &id, &pair, nullptr);
                        }
                    }
                }
            }
            it.UnvisitedBitMask &= ~it.Mask;
            FindFirstSetBit(&it);
        }
    }

    for (int32 i = 1; i <= SAEptr->MaxSubstances; ++i)
    {
        float* found = concMap.Find(i);
        float curConc = found ? *found : 0.0f;
        float diff = GetAddictionDataFactor(i, currentDay) - curConc;
        float addFactor = diff > 0.0f ? diff : 0.0f;
        if (addFactor > 0.0f)
        {
            AActiveSubstance* sub = SAEptr->GetSubstanceByIndex(i);
            Unknown_14047eec0(&tempCalcFactors->takenHealth, sub->BodyAddictionImpact, SAEptr, addFactor, false);
            Unknown_140480330(&tempCalcFactors->takenSpirit, sub->SpiritAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047f3a0(&tempCalcFactors->takenPerception, sub->PerceptionAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047ec30(&tempCalcFactors->takenBrainFuncs, sub->BrainFuncsAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047fff0(&tempCalcFactors->takenPhysical, sub->PhysicalAddictionImpact, SAEptr, addFactor, false);
        }
    }

    Unknown_14047eec0(&tempCalcFactors->takenHealth, bodyHealthRecovery, SAEptr, 0.0416666679f, false);
    Unknown_14046fa60(&tempCalcFactors->takenHealth, SAEptr);
    Unknown_140470470(&tempCalcFactors->takenSpirit, SAEptr);
    ClampPerceptionValues(&tempCalcFactors->takenPerception, SAEptr);

    UEB_BrainFunctions* bf = tempCalcFactors->takenBrainFuncs;
    UEB_BrainFunctions* bfMin = SAEptr->MinValues->brainFuncs;
    UEB_BrainFunctions* bfMax = SAEptr->MaxValues->brainFuncs;
    ClampFloatMin(bf->Mathematics, bfMin->Mathematics);
    ClampFloatMax(bf->Mathematics, bfMax->Mathematics);
    ClampFloatMin(bf->Navigation, bfMin->Navigation);
    ClampFloatMax(bf->Navigation, bfMax->Navigation);
    ClampFloatMin(bf->Observation, bfMin->Observation);
    ClampFloatMax(bf->Observation, bfMax->Observation);
    ClampFloatMin(bf->Communication, bfMin->Communication);
    ClampFloatMax(bf->Communication, bfMax->Communication);

    UEB_Physical* ph = tempCalcFactors->takenPhysical;
    UEB_Physical* phMin = SAEptr->MinValues->Physical;
    UEB_Physical* phMax = SAEptr->MaxValues->Physical;
    ClampFloatMin(ph->MovementSpeed, phMin->MovementSpeed);
    ClampFloatMax(ph->MovementSpeed, phMax->MovementSpeed);
    ClampFloatMin(ph->staminaMultiplier, phMin->staminaMultiplier);
    ClampFloatMax(ph->staminaMultiplier, phMax->staminaMultiplier);
    ClampFloatMin(ph->MovementCoordination, phMin->MovementCoordination);
    ClampFloatMax(ph->MovementCoordination, phMax->MovementCoordination);
    ClampFloatMin(ph->IrisDisfunction, phMin->IrisDisfunction);
    ClampFloatMax(ph->IrisDisfunction, phMax->IrisDisfunction);
    ClampFloatMin(ph->Seizures, phMin->Seizures);
    ClampFloatMax(ph->Seizures, phMax->Seizures);

    Unknown_14047eec0(&bodyHealth, tempCalcFactors->takenHealth, SAEptr, deltaHours, true);

    spiritAttitude->Afraid = 0.0f;
    spiritAttitude->Agrresive = 0.0f;
    spiritAttitude->Sad = 0.0f;
    spiritAttitude->Happy = 0.1f;
    spiritAttitude->Calm = 0.1f;
    spiritAttitude->Enraged = 0.0f;

    Perception->soundHal = 0.0f;
    Perception->VoiceHal = 0.0f;
    Perception->Scotomas = 0.0f;
    Perception->ColorTrans = 0.0f;
    Perception->SizeTrans = 0.0f;
    Perception->Contours = 0.0f;
    Perception->ImgCreation = 0.0f;
    Perception->SelfHearthHear = 0.0f;
    Perception->TimeMultiplier = 1.0f;
    Perception->FOVMultiplier = 1.0f;
    Perception->THC = 0.0f;
    Perception->THCSativa = 0.0f;
    Perception->Amfetamina = 0.0f;
    Perception->Metaamfetamina = 0.0f;
    Perception->MDMA = 0.0f;
    Perception->Ergolina = 0.0f;
    Perception->Tryptamina = 0.0f;
    Perception->Psylocybina = 0.0f;
    Perception->Alkaloid = 0.0f;
    Perception->Diamorfina = 0.0f;
    Perception->Piperydyna = 0.0f;

    brainFuncs->Mathematics = 1.0f;
    brainFuncs->Navigation = 1.0f;
    brainFuncs->Observation = 1.0f;
    physcials->MovementSpeed = 1.0f;
    brainFuncs->Communication = 1.0f;
    physcials->staminaMultiplier = 1.0f;
    physcials->MovementCoordination = 1.0f;
    physcials->IrisDisfunction = 0.0f;
    physcials->Seizures = 0.0f;

    UEB_Spirit* srcSp = tempCalcFactors->takenSpirit;
    spiritAttitude->innerType = srcSp->innerType;
    spiritAttitude->Afraid = srcSp->Afraid;
    spiritAttitude->Agrresive = srcSp->Agrresive;
    spiritAttitude->Sad = srcSp->Sad;
    spiritAttitude->Happy = srcSp->Happy;
    spiritAttitude->Calm = srcSp->Calm;
    spiritAttitude->Enraged = srcSp->Enraged;

    CopyPerceptionFields(&Perception, tempCalcFactors->takenPerception);

    UEB_BrainFunctions* srcBf = tempCalcFactors->takenBrainFuncs;
    brainFuncs->innerType = srcBf->innerType;
    brainFuncs->Mathematics = srcBf->Mathematics;
    brainFuncs->Navigation = srcBf->Navigation;
    brainFuncs->Observation = srcBf->Observation;
    brainFuncs->Communication = srcBf->Communication;

    UEB_Physical* srcPh = tempCalcFactors->takenPhysical;
    physcials->innerType = srcPh->innerType;
    physcials->MovementSpeed = srcPh->MovementSpeed;
    physcials->staminaMultiplier = srcPh->staminaMultiplier;
    physcials->MovementCoordination = srcPh->MovementCoordination;
    physcials->IrisDisfunction = srcPh->IrisDisfunction;
    physcials->Seizures = srcPh->Seizures;

    ++*reinterpret_cast<int32*>(unknown_478 + 0xc);
}
