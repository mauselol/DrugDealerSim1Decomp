// address: 0x14047ffd0
// name: UAbsorbedSubstanceComp::MergePerceptionImpact
// uses: Unknown_14047f3a0 = 0x14047f3a0
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_14047f3a0(class UEB_Perception** target, class UEB_Perception* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

void UAbsorbedSubstanceComp::MergePerceptionImpact(UEB_Perception* source, ASubstancesAndEffects* sae, float factor)
{
    Unknown_14047f3a0(&takenPerception, source, sae, factor, false);
}
