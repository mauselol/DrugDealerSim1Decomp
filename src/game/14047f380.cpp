// address: 0x14047f380
// name: UAbsorbedSubstanceComp::MergeHealthImpact
// uses: Unknown_14047eec0 = 0x14047eec0
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_14047eec0(class UEB_BodyHealth** target, class UEB_BodyHealth* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

void UAbsorbedSubstanceComp::MergeHealthImpact(UEB_BodyHealth* source, ASubstancesAndEffects* sae, float factor)
{
    Unknown_14047eec0(&takenHealth, source, sae, factor, false);
}
