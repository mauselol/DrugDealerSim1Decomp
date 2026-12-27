// address: 0x140480310
// name: UAbsorbedSubstanceComp::MergePhysicalImpact
// uses: Unknown_14047fff0 = 0x14047fff0
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_14047fff0(class UEB_Physical** target, class UEB_Physical* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

void UAbsorbedSubstanceComp::MergePhysicalImpact(UEB_Physical* source, ASubstancesAndEffects* sae, float factor)
{
    Unknown_14047fff0(&takenPhysical, source, sae, factor, false);
}
