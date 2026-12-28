// address: 0x14047ec10
// name: UAbsorbedSubstanceComp::MergeBrainFuncsImpact
// uses: Unknown_14047ec30 = 0x14047ec30
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_14047ec30(class UEB_BrainFunctions** target, class UEB_BrainFunctions* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

void UAbsorbedSubstanceComp::MergeBrainFuncsImpact(UEB_BrainFunctions* source, ASubstancesAndEffects* sae, float factor)
{
    Unknown_14047ec30(&takenBrainFuncs, source, sae, factor, false);
}
