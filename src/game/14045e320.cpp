// address: 0x14045e320
// name: AAS_THCSativa_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_THCSativa.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_Physical.h"
#include "core.h"

// Class evidence: the stored substance name "THCSativa".
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_THCSativa* AAS_THCSativa_Constructor(AAS_THCSativa* aThis)
{
    // The headers do not model inheritance: AAS_THCSativa has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;
    aThis->innerIndex = 2;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"THCSativa", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;
    Unknown_141192150(aThis, 0);
    aThis->PerceptionFastImpact->THCSativa = 0.8f;
    aThis->BaseFactors->addictiveness = 0.3f;
    aThis->BaseFactors->toleranceFactor = 0.5f;
    aThis->BaseFactors->rateAbsorption = 0.2f;
    aThis->BaseFactors->rateDecomposition = 1.0f;
    aThis->BaseFactors->rateExcretion = 3.0f;
    aThis->BodyFastImpact->heart = 0.1f;
    aThis->BodyFastImpact->circulatory = 0.1f;
    aThis->BodyFastImpact->nervousSystem = 0.2f;
    aThis->BodyAddictionImpact->nervousSystem = -0.05f;
    aThis->SpiritFastImpact->Afraid = -0.2f;
    aThis->SpiritFastImpact->Agrresive = -0.5f;
    aThis->SpiritFastImpact->Sad = -0.5f;
    aThis->SpiritFastImpact->Happy = 0.5f;
    aThis->SpiritFastImpact->Calm = 0.5f;
    aThis->SpiritFastImpact->Enraged = -0.5f;
    aThis->SpiritAddictionImpact->Afraid = 0.1f;
    aThis->SpiritAddictionImpact->Agrresive = 0.05f;
    aThis->SpiritAddictionImpact->Sad = 0.2f;
    aThis->SpiritAddictionImpact->Happy = -0.3f;
    aThis->SpiritAddictionImpact->Calm = -0.3f;
    aThis->SpiritAddictionImpact->Enraged = 0.1f;
    aThis->PerceptionFastImpact->FOVMultiplier = -0.1f;
    aThis->PerceptionFastImpact->TimeMultiplier = -0.05f;
    aThis->PhysicalFastImpact->MovementCoordination = -0.1f;
    aThis->PhysicalFastImpact->staminaMultiplier = 0.1f;
    return aThis;
}
