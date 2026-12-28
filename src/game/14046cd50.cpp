// address: 0x14046cd50
// name: UAbsorbedSubstanceComp::CalcInjection
// uses: UAddictionComp::GetDataLevel = 0x140477b60
// uses: AHumanoidActor::GetAddictionDataInFactor = 0x140475590
// uses: AHumanoidActor::GetToleranceDataInFactor = 0x140479e40
// uses: AActiveSubstance::GetPurityFactorIn = 0x140479170
// uses: Lerp = 0x140495e80
// uses: UAddictionComp::AddData = 0x1404689c0
#include "types/UAbsorbedSubstanceComp.h"
#include "types/AActiveSubstance.h"
#include "types/AHumanoidActor.h"
#include "types/UAddictionComp.h"
#include "types/UEB_BaseFactors.h"

float Lerp(float from, float to, float amount);

static inline float InverseLerpUnclamped(float from, float to, float value)
{
    if (from > to)
        return 1.0f - (value - to) / (from - to);
    return (value - from) / (to - from);
}

void UAbsorbedSubstanceComp::CalcInjection(AHumanoidActor* actor, float time)
{
    AActiveSubstance* drug = drugPointer;
    int32 index = drug->innerIndex;
    float addictedLevel = actor->AddictionData->GetDataLevel(index, time);
    float addictedFactor = actor->GetAddictionDataInFactor(index, addictedLevel, time);
    float toleranceLevel = actor->ToleranceData->GetDataLevel(index, time);
    float toleranceFactor = actor->GetToleranceDataInFactor(index, toleranceLevel, time);
    takeAddictedLevel = addictedLevel;
    takeAddictedFactor = addictedFactor;
    takeToleranceLevel = toleranceLevel;
    takeToleranceFactor = toleranceFactor;

    float purityFactor = drug->GetPurityFactorIn(takenBase->purity);
    drug = drugPointer;
    UEB_BaseFactors* base = takenBase;
    float alpha = InverseLerpUnclamped(drug->neutralQualityPoint, drug->goodQualityPoint, base->Quality);
    float mass = takenMass;
    calcPower = Lerp(1.0f, 2.0f, alpha) * purityFactor * mass;
    MassToPowerFactor = calcPower / mass;
    calcRateAbsorption = mass * base->rateAbsorption;
    calcRateDecomposition = mass * base->rateDecomposition;
    calcRateExcretion = mass * base->rateExcretion;
    float total = calcRateDecomposition + calcRateAbsorption + calcRateExcretion;

    actor->AddictionData->AddData(drug->innerIndex, time,
        (1.0f - takeToleranceFactor) * purityFactor * base->addictiveness,
        drug->addictionRecoveryDays, total * (1.0f / 12.0f));
    actor->ToleranceData->AddData(drugPointer->innerIndex, time,
        (1.0f - takeToleranceFactor) * purityFactor * takenBase->toleranceFactor,
        drugPointer->toleranceRecoveryDays, total * (1.0f / 24.0f));
    stillEffective = true;
    injectionCalculated = true;
}
