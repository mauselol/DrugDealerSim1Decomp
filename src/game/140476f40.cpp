// address: 0x140476f40
// name: UAbsorbedSubstance::GetCurrentConcentration
// uses: UAbsorbedSubstance::GetAbsorbedAmunt = 0x140475370
#include "types/UAbsorbedSubstance.h"

float UAbsorbedSubstance::GetCurrentConcentration(float currentTime)
{
    if (stillEffective == true)
    {
        float absorbDecompTime = (calcRateAbsorption + calcRateDecomposition) * (1.0f / 24.0f);
        float totalEndTime = calcRateExcretion * (1.0f / 24.0f) + absorbDecompTime + takenTime;
        if (currentTime < totalEndTime)
        {
            stillEffective = false;
            return 0.0f;
        }

        float absorbed = GetAbsorbedAmunt(currentTime);
        float decomposed;
        if (!(currentTime >= absorbDecompTime + takenTime))
            decomposed = 0.0f;
        else
            decomposed = calcPower;

        return absorbed - decomposed;
    }
    return 0.0f;
}
