// address: 0x14045e150
// name: AAS_THC_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_THC.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_Physical.h"
#include "core.h"

// Class evidence: the stored substance name "THC".
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_THC* AAS_THC_Constructor(AAS_THC* aThis)
{
    // The headers do not model inheritance: AAS_THC has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;
    aThis->innerIndex = 1;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"THC", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;
    Unknown_141192150(aThis, 0);
    aThis->PerceptionFastImpact->THC = 0.8f;
    aThis->BaseFactors->addictiveness = 0.3f;
    aThis->BaseFactors->toleranceFactor = 0.5f;
    aThis->BaseFactors->rateAbsorption = 0.15f;
    aThis->BaseFactors->rateDecomposition = 2.0f;
    aThis->BaseFactors->rateExcretion = 3.0f;
    aThis->BodyFastImpact->heart = 0.1f;
    aThis->BodyFastImpact->circulatory = 0.1f;
    aThis->BodyFastImpact->nervousSystem = 0.2f;
    aThis->SpiritFastImpact->Afraid = 0.0f;
    aThis->SpiritFastImpact->Agrresive = 0.3f;
    aThis->SpiritFastImpact->Sad = 0.0f;
    aThis->SpiritFastImpact->Happy = 0.2f;
    aThis->SpiritFastImpact->Calm = 0.15f;
    aThis->SpiritFastImpact->Enraged = 0.3f;
    aThis->PerceptionFastImpact->FOVMultiplier = -0.2f;
    aThis->PerceptionFastImpact->TimeMultiplier = -0.2f;
    aThis->PerceptionFastImpact->SelfHearthHear = 1.0f;
    aThis->PerceptionFastImpact->VoiceHal = 1.0f;
    aThis->PerceptionFastImpact->soundHal = 1.0f;
    aThis->PhysicalFastImpact->MovementCoordination = -0.1f;
    aThis->PhysicalFastImpact->staminaMultiplier = -0.1f;
    return aThis;
}
