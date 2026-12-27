// address: 0x1404913d0
// name: UAbsorbedSubstanceComp::SubstanceHaveExcreted
#include "types/UAbsorbedSubstanceComp.h"

bool UAbsorbedSubstanceComp::SubstanceHaveExcreted(float currentTime)
{
    return currentTime > (calcRateDecomposition + calcRateAbsorption + calcRateExcretion) * (1.0f / 24.0f) + takenTime;
}
