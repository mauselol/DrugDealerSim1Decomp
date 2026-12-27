// address: 0x140479130
// name: UAbsorbedSubstance::GetPurityFactor
// uses: AActiveSubstance::GetPurityFactorIn = 0x140479170
#include "types/UAbsorbedSubstance.h"
#include "types/AActiveSubstance.h"
#include "types/UEB_BaseFactors.h"

float UAbsorbedSubstance::GetPurityFactor()
{
    return drugPointer->GetPurityFactorIn(takenBase->purity);
}
