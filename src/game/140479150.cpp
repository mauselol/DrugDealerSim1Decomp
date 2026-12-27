// address: 0x140479150
// name: UAbsorbedSubstanceComp::GetPurityFactor
// uses: AActiveSubstance::GetPurityFactorIn = 0x140479170
#include "types/UAbsorbedSubstanceComp.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"

float UAbsorbedSubstanceComp::GetPurityFactor()
{
    return drugPointer->GetPurityFactorIn(takenBase->purity);
}
