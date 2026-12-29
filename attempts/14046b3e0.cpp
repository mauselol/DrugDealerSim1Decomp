// address: 0x14046b3e0
// name: AHumanoidActor::CalcSubstanceFactors
// attempt: 329 of 4043 bytes right, 553 of 783 instructions match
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
static __forceinline void EmptyBits(FAllocationBits& bits)
{
    bits.NumBits = 0;
    if (bits.MaxBits != 0)
    {
        bits.MaxBits = 0;
        ResizeBitArray(&bits, 0);
    }
}

struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct ConcentrationElement
{
    struct
    {
        int32 Key;
        float Value;
    } Pair;
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHash
{
    FSetElementId Inline[2];
    FSetElementId* Secondary;
    // Unreal's inline allocator: the heap pointer if there is one, else the inline buckets.
    __forceinline FSetElementId* GetAllocation() const
    {
        const uint64 a = reinterpret_cast<uint64>(Secondary);
        return reinterpret_cast<FSetElementId*>(a | (-static_cast<int64>(!a) & reinterpret_cast<uint64>(Inline)));
    }
};

struct ConcentrationMap
{
    TArray<ConcentrationElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex, NumFreeIndices;
    FHash Hash;
    int32 HashSize;

    __forceinline FSetElementId& GetTypedHash(int32 key) const
    {
        return Hash.GetAllocation()[key & (HashSize - 1)];
    }

    __forceinline FSetElementId FindId(int32 key) const
    {
        if (Elements.Num - NumFreeIndices)
            for (FSetElementId id = GetTypedHash(key); id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
                if (Elements.Data[id.Index].Pair.Key == key) return id;
        return FSetElementId(-1);
    }
    __forceinline ConcentrationElement* Find(int32 key)
    {
        FSetElementId id = FindId(key);
        if (id.IsValidId()) return &Elements.Data[id.Index];
        return 0;
    }
    __forceinline bool Contains(int32 key) const { return FindId(key).IsValidId(); }
    __forceinline float& operator[](int32 key) { return Find(key)->Pair.Value; }

    __forceinline void Add(const int32& key, const float& value)
    {
        struct { const int32* Key; const float* Value; } pair = { &key, &value };
        int32 id;
        Unknown_14045b930(this, &id, &pair, nullptr);
    }

    __forceinline void Empty()
    {
        Elements.Num = 0;
        if (Elements.Max != 0)
            ResizeSetElements(this, 0);
        FirstFreeIndex = -1;
        NumFreeIndices = 0;
        EmptyBits(AllocationFlags);
        for (int32 i = 0, count = HashSize; i < count; ++i)
            GetTypedHash(i) = FSetElementId(-1);
    }
};

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = BitWords(flags);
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

template <typename T>
struct TSetView
{
    struct FElement
    {
        T Value;
        int32 HashNextId;
        int32 HashIndex;
    };

    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    uint8 Hash[0x18];

    __forceinline int32 Num() const { return Elements.Num - NumFreeIndices; }
};

template <typename T>
struct TSparseIterator
{
    const TSetView<T>* Set;
    FSetBitIterator Bits;

    __forceinline TSparseIterator(const TSetView<T>& set, const FSetBitIterator& bits)
        : Set(&set), Bits(bits) {}
};

template <typename T>
struct TSetIterator
{
    TSparseIterator<T> ElementIt;

    __forceinline TSetIterator(const TSparseIterator<T>& it) : ElementIt(it) {}
    __forceinline const T& operator*() const
    {
        return ElementIt.Set->Elements.Data[ElementIt.Bits.CurrentBitIndex].Value;
    }
    __forceinline TSetIterator& operator++()
    {
        ElementIt.Bits.UnvisitedBitMask &= ~ElementIt.Bits.Mask;
        FindFirstSetBit(&ElementIt.Bits);
        return *this;
    }
    __forceinline bool operator!=(const TSetIterator& other) const
    {
        return ElementIt.Bits.CurrentBitIndex != other.ElementIt.Bits.CurrentBitIndex ||
               ElementIt.Bits.Array != other.ElementIt.Bits.Array || ElementIt.Set != other.ElementIt.Set;
    }
};

template <typename T>
static __forceinline TSetIterator<T> begin(const TSetView<T>& set)
{
    return TSparseIterator<T>(set, MakeBitIterator(set.AllocationFlags, 0));
}

template <typename T>
static __forceinline TSetIterator<T> end(const TSetView<T>& set)
{
    return TSparseIterator<T>(set, MakeBitIterator(set.AllocationFlags, set.AllocationFlags.NumBits));
}

static __forceinline float ExcretedAmount(UAbsorbedSubstanceComp* substance, float start, float end, float time)
{
    float progress = 0.0f;
    if (time < start) return 0.0f;
    float mass = substance->takenMass;
    if (time >= end) return mass;
    float fraction = substance->GetDecompositedAmount(time) / mass;
    if (start > end)
        progress = 1.0f - InverseLerp(end, start, time, false);
    else if (time <= start)
        progress = 0.0f;
    else
        progress = (time - start) / (end - start);
    return mass * progress * fraction;
}

static __forceinline float CurrentConcentration(UAbsorbedSubstanceComp* comp, float time)
{
    comp->tempCheckTime = (comp->calcRateAbsorption + comp->calcRateDecomposition + comp->calcRateExcretion) / 24.0f;
    float start = comp->takenTime;
    float end = start + comp->tempCheckTime;
    if (end < time)
    {
        comp->stillEffective = false;
        return 0.0f;
    }
    float decomposed = comp->GetDecompositedAmount(time);
    return (decomposed - ExcretedAmount(comp, start, end, time)) * comp->MassToPowerFactor;
}

static __forceinline void AddSubstanceFactors(UAbsorbedSubstanceComp* target, UAbsorbedSubstanceComp* comp,
                                             ASubstancesAndEffects* sae, float power)
{
    float effFactor = (1.0f - comp->takeToleranceFactor) * power;
    if (effFactor > 0.0f)
    {
        Unknown_14047eec0(&target->takenHealth, comp->takenHealth, sae, effFactor, false);
        Unknown_140480330(&target->takenSpirit, comp->takenSpirit, sae, effFactor, false);
        Unknown_14047f3a0(&target->takenPerception, comp->takenPerception, sae, effFactor, false);
        Unknown_14047ec30(&target->takenBrainFuncs, comp->takenBrainFuncs, sae, effFactor, false);
        Unknown_14047fff0(&target->takenPhysical, comp->takenPhysical, sae, effFactor, false);
    }
}

static __forceinline void ClampBrainFunctionsValues(UEB_BrainFunctions** target, ASubstancesAndEffects* sae)
{
    if (sae->MinValues->brainFuncs->Mathematics > (*target)->Mathematics)
        (*target)->Mathematics = sae->MinValues->brainFuncs->Mathematics;
    if (sae->MaxValues->brainFuncs->Mathematics < (*target)->Mathematics)
        (*target)->Mathematics = sae->MaxValues->brainFuncs->Mathematics;
    if (sae->MinValues->brainFuncs->Navigation > (*target)->Navigation)
        (*target)->Navigation = sae->MinValues->brainFuncs->Navigation;
    if (sae->MaxValues->brainFuncs->Navigation < (*target)->Navigation)
        (*target)->Navigation = sae->MaxValues->brainFuncs->Navigation;
    if (sae->MinValues->brainFuncs->Observation > (*target)->Observation)
        (*target)->Observation = sae->MinValues->brainFuncs->Observation;
    if (sae->MaxValues->brainFuncs->Observation < (*target)->Observation)
        (*target)->Observation = sae->MaxValues->brainFuncs->Observation;
    if (sae->MinValues->brainFuncs->Communication > (*target)->Communication)
        (*target)->Communication = sae->MinValues->brainFuncs->Communication;
    if (sae->MaxValues->brainFuncs->Communication < (*target)->Communication)
        (*target)->Communication = sae->MaxValues->brainFuncs->Communication;
}

static __forceinline void ClampPhysicalValues(UEB_Physical** target, ASubstancesAndEffects* sae)
{
    if (sae->MinValues->Physical->MovementSpeed > (*target)->MovementSpeed)
        (*target)->MovementSpeed = sae->MinValues->Physical->MovementSpeed;
    if (sae->MaxValues->Physical->MovementSpeed < (*target)->MovementSpeed)
        (*target)->MovementSpeed = sae->MaxValues->Physical->MovementSpeed;
    if (sae->MinValues->Physical->staminaMultiplier > (*target)->staminaMultiplier)
        (*target)->staminaMultiplier = sae->MinValues->Physical->staminaMultiplier;
    if (sae->MaxValues->Physical->staminaMultiplier < (*target)->staminaMultiplier)
        (*target)->staminaMultiplier = sae->MaxValues->Physical->staminaMultiplier;
    if (sae->MinValues->Physical->MovementCoordination > (*target)->MovementCoordination)
        (*target)->MovementCoordination = sae->MinValues->Physical->MovementCoordination;
    if (sae->MaxValues->Physical->MovementCoordination < (*target)->MovementCoordination)
        (*target)->MovementCoordination = sae->MaxValues->Physical->MovementCoordination;
    if (sae->MinValues->Physical->IrisDisfunction > (*target)->IrisDisfunction)
        (*target)->IrisDisfunction = sae->MinValues->Physical->IrisDisfunction;
    if (sae->MaxValues->Physical->IrisDisfunction < (*target)->IrisDisfunction)
        (*target)->IrisDisfunction = sae->MaxValues->Physical->IrisDisfunction;
    if (sae->MinValues->Physical->Seizures > (*target)->Seizures)
        (*target)->Seizures = sae->MinValues->Physical->Seizures;
    if (sae->MaxValues->Physical->Seizures < (*target)->Seizures)
        (*target)->Seizures = sae->MaxValues->Physical->Seizures;
}
}

static __forceinline void AccumulateSubstances(AHumanoidActor* actor, const TSetView<UAbsorbedSubstanceComp*>& substances,
                                                ConcentrationMap& concMap, float currentDay)
{
    for (UAbsorbedSubstanceComp* const& comp : substances)
    {
        if (comp && comp->stillEffective == true)
        {
            float power = CurrentConcentration(comp, currentDay);
            if (power > 0.0f)
            {
                AddSubstanceFactors(actor->tempCalcFactors, comp, actor->SAEptr, power);
                if (concMap.Contains(comp->substanceIndex))
                    concMap[comp->substanceIndex] += power;
                else
                    concMap.Add(comp->substanceIndex, power);
            }
            else
            {
                float duration = (comp->calcRateAbsorption + comp->calcRateDecomposition + comp->calcRateExcretion) / 24.0f;
                if (comp->takenTime + duration < currentDay)
                    comp->stillEffective = false;
            }
        }
    }
}

static __forceinline float CurrentDay()
{
    if (gNextSingleton->worldAssigned == true && gNextSingleton->WTAC)
    {
        ATimeProfile* profile = gNextSingleton->WTAC->timeProfileInstance;
        return profile ? profile->dayFloatResult() : 0.0f;
    }
    return 0.0f;
}

void AHumanoidActor::CalcSubstanceFactors(float deltaTime)
{
    ConcentrationMap& concMap = *reinterpret_cast<ConcentrationMap*>(curConcetrations_raw);
    concMap.Empty();

    tempCalcFactors->InitFactorHandler();

    float currentDay = CurrentDay();

    float deltaHours = deltaTime * (1.0f / 3600.0f);
    typedef TSetView<UAbsorbedSubstanceComp*> FSubstanceSet;
    InBodySubsCount = reinterpret_cast<const FSubstanceSet*>(inBodySubstances_raw)->Num();
    if (InBodySubsCount >= 1)
    {
        const FSubstanceSet& substances = *reinterpret_cast<const FSubstanceSet*>(inBodySubstances_raw);
        AccumulateSubstances(this, substances, concMap, currentDay);
    }

    int32 maxSubstances = SAEptr->MaxSubstances;
    for (int32 i = 1; i <= maxSubstances; ++i)
    {
        float curConc = 0.0f;
        if (concMap.Contains(i))
            curConc = concMap[i];
        float diff = GetAddictionDataFactor(i, currentDay) - curConc;
        float addFactor = diff > 0.0f ? diff : 0.0f;
        if (addFactor > 0.0f)
        {
            ASubstancesAndEffects* sae = SAEptr;
            AActiveSubstance* sub = sae->GetSubstanceByIndex(i);
            Unknown_14047eec0(&tempCalcFactors->takenHealth, sub->BodyAddictionImpact, sae, addFactor, false);
            Unknown_140480330(&tempCalcFactors->takenSpirit, sub->SpiritAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047f3a0(&tempCalcFactors->takenPerception, sub->PerceptionAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047ec30(&tempCalcFactors->takenBrainFuncs, sub->BrainFuncsAddictionImpact, SAEptr, addFactor, false);
            Unknown_14047fff0(&tempCalcFactors->takenPhysical, sub->PhysicalAddictionImpact, SAEptr, addFactor, false);
        }
    }

    Unknown_14047eec0(&tempCalcFactors->takenHealth, bodyHealthRecovery, SAEptr, 1.0f / 24.0f, false);
    Unknown_14046fa60(&tempCalcFactors->takenHealth, SAEptr);
    Unknown_140470470(&tempCalcFactors->takenSpirit, SAEptr);
    ClampPerceptionValues(&tempCalcFactors->takenPerception, SAEptr);

    ClampBrainFunctionsValues(&tempCalcFactors->takenBrainFuncs, SAEptr);
    ClampPhysicalValues(&tempCalcFactors->takenPhysical, SAEptr);

    Unknown_14047eec0(&bodyHealth, tempCalcFactors->takenHealth, SAEptr, deltaHours, true);

    UEB_Spirit* spirit = spiritAttitude;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.1f;
    spirit->Calm = 0.1f;
    spirit->Enraged = 0.0f;

    UEB_Perception* perception = Perception;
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

    UEB_BrainFunctions* brain = brainFuncs;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    UEB_Physical* physical = physcials;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;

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

    ++unknown_484;
}
