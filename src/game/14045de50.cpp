// address: 0x14045de50
// name: AAS_Amfetamina_Constructor
// uses: AActiveSubstance_Constructor = 0x14045e5d0
// uses: FNameConstruct = 0x1405b4190
// uses: Unknown_141192150 = 0x141192150
// uses: VTable_141fa1968 = 0x141fa1968
#include "types/AAS_Amfetamina.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"
#include "types/UEB_Perception.h"
#include "core.h"

// Class evidence: the stored name string "Amfetamina" matches AAS_Amfetamina.
FName* FNameConstruct(FName*, const wchar_t*, int32);
AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self);
void Unknown_141192150(void* obj, uint8 flag);
extern void* VTable_141fa1968[];

AAS_Amfetamina* AAS_Amfetamina_Constructor(AAS_Amfetamina* aThis)
{
    // The headers do not model inheritance: AAS_Amfetamina has exactly the fields of its Unreal parent.
    AActiveSubstance_Constructor(reinterpret_cast<AActiveSubstance*>(aThis));
    void* vtbl = VTable_141fa1968;
    aThis->innerIndex = 3;
    *(void**)aThis = vtbl;
    FName localName;
    aThis->substanceName = *FNameConstruct(&localName, L"Amfetamina", 1);
    *(uint8*)((uint8*)aThis + 0x34) &= 0xf9;   // offset 0x34: flags byte (no known field)
    Unknown_141192150(aThis, 0);
    aThis->PerceptionFastImpact->Amfetamina = 0.8f;
    aThis->BaseFactors->addictiveness = 0.7f;
    aThis->BaseFactors->toleranceFactor = 0.5f;
    aThis->BaseFactors->rateAbsorption = 0.05f;
    aThis->BaseFactors->rateDecomposition = 3.0f;
    aThis->BaseFactors->rateExcretion = 12.0f;
    return aThis;
}
